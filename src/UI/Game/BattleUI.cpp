#include "BattleUI.hpp"
#include <algorithm>
#include <cctype>
#include <deque>
#include <format>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>
#include "../../entities/CharacterEnums.hpp"
#include "../../entities/Combatant.hpp"
#include "../../helpers/magic_enum.hpp"
#include "../../entities/EnemyLineup.hpp"
#include "../Color/Theme.hpp"

// Battle screen layout (panels are filled blocks; ◆ marks each header):
//
//  ◆ TURN ORDER   ◆ ENEMIES                          WAVE 1/1   ◆ TARGET
//  ▶ St Stelle 0  [card A] [card B] [card C] [card D] [card E]  portrait, HP,
//    M7 March 7th          ▲ TARGET                             SPD, weakness,
//    VR Void ...            BLAST · 3 TARGETS                   who's in range
//    ...          ◆ PARTY
//                 [Stelle] [March 7th] [Dan Heng] [Natasha]
//                 [Q] Basic  [E] Skill  [R] Ultimate   SP ◆◆◆◇◇  ◆ SKILL · BLAST
//                 ◆ LOG                                          ability name,
//                 › whatever the abilities wrote to std::cout    description
//  ←→ target   Q basic   E skill   ⏎ confirm
namespace {

// ---- Layout -----------------------------------------------------------------
constexpr int LEFT_W   = 26;   // turn order column
constexpr int RIGHT_W  = 32;   // target / ability column
constexpr int ENEMY_H  = 11;   // header, cursor row, card, cursor row, summary
constexpr int PARTY_H  = 13;
constexpr int ACTION_H = 3;
constexpr int MIN_LOG_H = 5;
constexpr int ENEMY_SLOTS = 5;
constexpr int PARTY_SLOTS = 4;
constexpr int MIN_ENEMY_CARD = 16;
constexpr int CARD_H = 7;

constexpr int MIN_CENTER_W = ENEMY_SLOTS * MIN_ENEMY_CARD + 4;
constexpr int MIN_W = 1 + LEFT_W + 1 + MIN_CENTER_W + 1 + RIGHT_W + 1;
constexpr int MIN_H = 1 + ENEMY_H + 1 + PARTY_H + 1 + ACTION_H + 1 + MIN_LOG_H + 1;

// ---- Placeholder stats ------------------------------------------------------
// TODO: replace once Character/Enemy expose energy, toughness, weaknesses and
// skill points.
constexpr int DEMO_ENERGY[4]  = {6, 10, 3, 0};
constexpr int DEMO_ENERGY_MAX = 10;
constexpr int DEMO_SP         = 3;
constexpr int MAX_SP          = 5;
constexpr int DEMO_TOUGHNESS     = 5;
constexpr int DEMO_TOUGHNESS_MAX = 10;
constexpr Element DEMO_WEAKNESS[] = {Element::Physical, Element::Ice};

enum class Mode {
    NORMAL,
    TARGETING,
};

enum class Panel {
    TURNORDER,
    ACTION
};

// How an enemy card is highlighted.
enum class CardState { Idle, Splash, Target, Acting };

std::string upper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return s;
}

// Two-letter tag for a portrait: "March 7th" -> "M7", "Stelle" -> "St".
std::string initials(const std::string& name) {
    size_t space = name.find(' ');
    if (space != std::string::npos && space + 1 < name.size()) {
        return std::string{name[0], name[space + 1]};
    }
    return name.substr(0, 2);
}

// A boxed placeholder where character art would go.
void portrait(tui::Canvas& c, int y, int x, int h, int w, const std::string& name,
              uint32_t border, uint32_t fg) {
    c.box(y, x, h, w, border);
    std::string tag = initials(name);
    c.text(y + h / 2, x + (w - tui::width(tag)) / 2, tag, fg, NCSTYLE_BOLD);
}

// "HP ━━━━━━━━━" across the card.
void labelledBar(tui::Canvas& c, int y, const char* label, int cur, int max, uint32_t fill) {
    c.text(y, 1, label, theme::MUTED);
    c.bar(y, 4, c.w() - 5, cur, max, fill);
}

void statLine(tui::Canvas& c, int y, int x, const std::string& label, const std::string& value) {
    int used = c.text(y, x, label, theme::MUTED);
    c.text(y, x + used + 1, value, theme::TEXT);
}

void enemyCard(tui::Canvas card, Enemy* enemy, const std::string& label, CardState state) {
    const bool alive = enemy->isAlive();
    if (state == CardState::Target || state == CardState::Acting) card.fill(theme::SELECT);
    else if (state == CardState::Splash) card.fill(theme::CARD);

    card.text(0, 1, label, alive ? theme::TEXT : theme::FAINT, NCSTYLE_BOLD);

    uint32_t border = theme::LINE;
    if (state == CardState::Acting) border = theme::GOLD;
    portrait(card, 1, 1, 3, 7, enemy->getName(), border, alive ? theme::MUTED : theme::FAINT);

    statLine(card, 1, 9, "HP", std::to_string(enemy->getHealth()));
    for (int i = 0; i < 2; i++) {   // TODO: real weaknesses
        card.text(2 + i, 9, theme::elementTag(DEMO_WEAKNESS[i]), theme::element(DEMO_WEAKNESS[i]));
    }

    labelledBar(card, 4, "HP", enemy->getHealth(), enemy->getMaxHealth(), theme::RED);
    labelledBar(card, 5, "TG", enemy->getToughnessBar(), enemy->getMaxToughness(), theme::WHITE);   // TODO: real toughness

    if (!alive)                          card.text(6, 1, "× DEFEATED", theme::FAINT);
    else if (state == CardState::Acting) card.text(6, 1, "● ACTING", theme::GOLD, NCSTYLE_BOLD);
    else if (state == CardState::Splash) card.text(6, 1, "▲ TARGET", theme::CYAN, NCSTYLE_BOLD);
}

// The target cursor: four corner brackets on the ring of cells just outside the
// rectangle (y, x, h, w), so they frame a card without covering anything on it.
//
//   ┏━━          ━━┓
//   ┃  [ card ]    ┃
//   ┃              ┃
//   ┗━━          ━━┛
void targetCursor(tui::Canvas& c, int y, int x, int h, int w, uint32_t color, uint32_t bg) {
    const int top = y - 1, bottom = y + h, left = x - 1, right = x + w;
    auto put = [&](int row, int col, const char* glyphs) {
        c.text(row, col, glyphs, color, bg, NCSTYLE_BOLD);
    };
    put(top,        left,      "┏━━");
    put(top,        right - 2, "━━┓");
    put(top + 1,    left,      "┃");
    put(top + 1,    right,     "┃");
    put(bottom - 1, left,      "┃");
    put(bottom - 1, right,     "┃");
    put(bottom,     left,      "┗━━");
    put(bottom,     right - 2, "━━┛");
}

void partyCard(tui::Canvas card, Character* character, int slot, bool isActive, CardState state) {
    if (isActive) card.fill(theme::SELECT);
    const uint32_t elem = theme::element(character->getElement());

    int x = 1;
    if (isActive) x += card.text(0, x, "▶ ", theme::GOLD, NCSTYLE_BOLD);
    card.text(0, x, character->getName(), isActive ? theme::GOLD : theme::TEXT, NCSTYLE_BOLD);
    card.textRight(0, card.w() - 1, theme::elementTag(character->getElement()), elem);

    portrait(card, 1, 1, 3, 8, character->getName(), isActive ? elem : theme::LINE, elem);
    statLine(card, 1, 10, "HP", std::to_string(character->getHealth()));
    statLine(card, 2, 10, "ATK", std::to_string(character->getAtk()));
    statLine(card, 3, 10, "SPD", std::format("{:.0f}", character->getSpd()));

    // Health
    const int hp = character->getHealth(), maxHp = character->getMaxHealth(), shield = character->getShield();
    labelledBar(card, 4, "HP", hp, maxHp, theme::allyHp(hp, maxHp));
    labelledBar(card, 5, "HP", shield, maxHp, theme::WHITE);

    // TODO: real energy
    const bool ultReady = DEMO_ENERGY[slot] >= DEMO_ENERGY_MAX;
    labelledBar(card, 6, "EN", DEMO_ENERGY[slot], DEMO_ENERGY_MAX, ultReady ? theme::GOLD : theme::CYAN);

    const std::string key = "[" + std::to_string(slot + 1) + "] ";
    int kx = 1 + card.text(6, 1, key, ultReady ? theme::GOLD : theme::FAINT, NCSTYLE_BOLD);
    if (ultReady) card.text(6, kx, "◆ ULT READY", theme::GOLD, NCSTYLE_BOLD);
    else          card.text(6, kx, "ULT", theme::FAINT);
}

// The scrolling log: whatever the game printed during this battle, newest last.
void drawLog(tui::Canvas area, size_t logStart) {
    tui::Canvas inner = tui::panel(area, "LOG");
    std::vector<std::string> lines = tui::logLines();
    if (logStart >= lines.size()) {
        inner.text(0, 0, "Nothing has happened yet.", theme::FAINT, NCSTYLE_ITALIC);
        return;
    }

    struct Row { std::string text; bool first; bool newest; };
    std::vector<Row> rows;
    for (size_t i = logStart; i < lines.size(); i++) {
        std::vector<std::string> wrapped = tui::wrap(lines[i], inner.w() - 2);
        for (size_t r = 0; r < wrapped.size(); r++) {
            rows.push_back({wrapped[r], r == 0, i + 1 == lines.size()});
        }
    }

    const int shown = std::min<int>(static_cast<int>(rows.size()), inner.h());
    const size_t from = rows.size() - shown;
    for (int i = 0; i < shown; i++) {
        const Row& row = rows[from + i];
        if (row.first) inner.text(i, 0, "›", theme::FAINT);
        inner.text(i, 2, row.text, row.newest ? theme::TEXT : theme::MUTED);
    }
}

// Portrait and stats of one enemy, for the right-hand column.
void enemyDetail(tui::Canvas& c, Enemy* enemy, const std::string& label, int slot, uint32_t accent) {
    portrait(c, 1, 0, 5, 10, enemy->getName(), accent, accent);

    c.text(1, 12, label, theme::TEXT, NCSTYLE_BOLD);
    c.text(2, 12, std::string("Enemy · slot ") + static_cast<char>('A' + slot), theme::MUTED);
    statLine(c, 4, 12, "HP", std::to_string(enemy->getHealth()) + "/" +
                                 std::to_string(enemy->getMaxHealth()));
    statLine(c, 5, 12, "SPD", std::format("{:.0f}", enemy->getSpd()));

    c.bar(7, 0, c.w(), enemy->getHealth(), enemy->getMaxHealth(), theme::RED);

    c.text(9, 0, "WEAK", theme::FAINT);
    int x = 6;
    for (Element e : DEMO_WEAKNESS) {   // TODO: real weaknesses
        x += c.text(9, x, theme::elementTag(e), theme::element(e), NCSTYLE_BOLD) + 1;
    }
    statLine(c, 10, 0, "ATK ", std::to_string(enemy->getAtk()));
    statLine(c, 10, 14, "DEF", std::to_string(enemy->getDef()));
    statLine(c, 11, 0, "AV  ", std::format("{:.0f}", enemy->getActionLeft()));
    statLine(c, 11, 14, "ID ", enemy->getId());
}

} // namespace

enum class CombatantTurn;


void BattleUI::battleWin(Combatant* combatant, int& abilityHighlight, int& cursor, bool& endTurn, AllyAbility* ability, std::unordered_set<int>& targets, 
    std::unordered_set<int>& allies, Target& targetGroup, bool& abilityInvoked, CombatantTurn& turn, Session& session) {

    targetGroup = ability->getTarget();
    auto& currentWave = session.getWaveNow()->getLineup();
    auto character = dynamic_cast<Character*>(combatant);
    auto enemy = dynamic_cast<Enemy*>(combatant);
    auto& characters = session.getCharacters();

    // Two independent cursors: `cursor` walks the enemy wave, `allyCursor` walks the
    // party. Left/right moves whichever one the current ability targets; the other
    // stays where it was.
    const int lastEnemySlot = (int)currentWave.size() - 1;
    const int lastAllySlot  = std::min((int)characters.size(), PARTY_SLOTS) - 1;
    cursor     = std::clamp(cursor, 0, std::max(0, lastEnemySlot));
    allyCursor = std::clamp(allyCursor, 0, std::max(0, lastAllySlot));
    auto activeCursor = [&]() -> int& { return targetGroup == Target::ENEMY ? cursor : allyCursor; };

    // Action Bar
    auto& entityActionBar = session.getEntityActionBar();

    Combatant* active = entityActionBar.getQueue().empty() ? nullptr : entityActionBar.getQueue().front();

    // Wave slot of an enemy in the current wave, or -1.
    auto slotOf = [&](const Combatant* c) {
        for (int i = 0; i < (int)currentWave.size(); i++) {
            
            if (currentWave[i].get() == c) return i;
        }
        return -1;
    };
    // Every enemy shares a name, so enemies are labelled by their slot: "Void Ranger B".
    auto labelOf = [&](const Combatant* c) {
        int slot = slotOf(c);
        if (slot < 0 || !dynamic_cast<const Enemy*>(c)) return c->getName();
        return c->getName() + " " + static_cast<char>('A' + slot);
    };

    auto draw = [&](Combatant* combatant, int& abilityHighlight, int& cursor) {

        // ---- Targets: which enemy slots the current ability would hit ----
        targets.clear();
        allies.clear();

        // Insert targets
        if (targetGroup == Target::ENEMY) {
            for (int i = 0; i < (int)currentWave.size(); i++) {
                if (!currentWave[i]) continue;   // empty slot
                if (cursor == i && (ability->getScope() == Scope::Single || ability->getScope() == Scope::Bounce)) {
                    targets.insert(i);
                } else if (ability->getScope() == Scope::Blast && (cursor - 1 <= i && cursor + 1 >= i)) {
                    targets.insert(i);
                }
            }            
        } else {
            for (int i = 0; i < (int)characters.size(); i++) {
                if (!characters[i]) continue;
                if (allyCursor == i) {
                    allies.insert(i);
                }
            }
        }

        // Insert allies


        tui::Canvas root = screen.begin();
        if (!tui::requireSize(root, MIN_H, MIN_W)) {
            tui::render();
            return;
        }

        const bool allyTurn = (turn == CombatantTurn::ALLY);
        const int contentH = root.h() - 2;                 // row 0 is margin, last row is hints
        const int centerW  = root.w() - 4 - LEFT_W - RIGHT_W;
        const int xLeft = 1, xCenter = xLeft + LEFT_W + 1, xRight = xCenter + centerW + 1;
        const int yParty  = 1 + ENEMY_H + 1;
        const int yAction = yParty + PARTY_H + 1;
        const int yLog    = yAction + ACTION_H + 1;

        // ---- TURN ORDER ----
        {
            tui::Canvas inner = tui::panel(root.sub(1, xLeft, contentH, LEFT_W), "TURN ORDER");
            auto& queue = entityActionBar.getQueue();
            const int step = ((int)queue.size() * 2 <= inner.h() - 3) ? 2 : 1;
            for (int i = 0; i < (int)queue.size(); i++) {
                const int row = 1 + i * step;
                if (row >= inner.h() - 2) break;

                Combatant* entry = queue[i];
                auto* ally = dynamic_cast<Character*>(entry);
                const bool first = (i == 0);
                const uint32_t rowBg = first ? theme::SELECT : inner.bg();
                if (first) inner.fillRow(row, rowBg);

                if (first) inner.text(row, 0, "▶", theme::GOLD, rowBg, NCSTYLE_BOLD);
                inner.text(row, 2, initials(entry->getName()),
                           ally ? theme::element(ally->getElement()) : theme::RED,
                           theme::CARD, NCSTYLE_BOLD);
                inner.text(row, 5, labelOf(entry),
                           first ? theme::TEXT : (ally ? theme::TEXT : theme::MUTED),
                           rowBg, first ? NCSTYLE_BOLD : NCSTYLE_NONE);

                std::string av = std::format("{:.0f}", entry->getActionLeft());
                inner.text(row, inner.w() - tui::width(av), av,
                           first ? theme::GOLD : theme::MUTED, rowBg,
                           first ? NCSTYLE_BOLD : NCSTYLE_NONE);
            }
            inner.text(inner.h() - 1, 0, "AV · lower acts sooner", theme::FAINT);
        }

        // ---- ENEMIES ----
        {
            const auto& waves = session.getWaves();
            int waveIndex = 0;
            for (int i = 0; i < (int)waves.size(); i++) {
                if (waves[i].get() == session.getWaveNow()) waveIndex = i;
            }
            std::string wave = "WAVE " + std::to_string(waveIndex + 1) + "/" + std::to_string(waves.size());

            tui::Canvas area  = root.sub(1, xCenter, ENEMY_H, centerW);
            tui::Canvas inner = tui::panel(area, "ENEMIES", wave);
            const int slotW = inner.w() / ENEMY_SLOTS;
            int cursorSlot = -1;
            for (int i = 0; i < (int)currentWave.size(); i++) {
                if (!currentWave[i]) continue;   // empty slot, draw nothing

                Enemy* waveEnemy = currentWave[i].get();
                CardState state = CardState::Idle;
                if (!allyTurn && waveEnemy == enemy)  state = CardState::Acting;
                else if (allyTurn && targets.count(i)) state = (i == cursor) ? CardState::Target
                                                                              : CardState::Splash;
                if (state == CardState::Target) cursorSlot = i;
                enemyCard(inner.sub(1, i * slotW, CARD_H, slotW - 1), waveEnemy, labelOf(waveEnemy), state);
            }

            const int footer = 2 + CARD_H;   // below the target cursor's bottom row
            if (allyTurn) {
                std::string summary = upper(ability->printScope()) + " · " +
                                      std::to_string(targets.size()) +
                                      (targets.size() == 1 ? " TARGET" : " TARGETS");
                inner.textCenter(footer, summary, theme::CYAN, NCSTYLE_BOLD);
            } else {
                inner.textCenter(footer, upper(labelOf(combatant)) + " IS ACTING", theme::GOLD, NCSTYLE_BOLD);
            }

            // Drawn last, on the panel itself (inner starts 1 row / 2 cols in),
            // so the brackets can use the padding beside slot A.
            if (cursorSlot >= 0) {
                targetCursor(area, 1 + 1, 2 + cursorSlot * slotW, CARD_H, slotW - 1,
                             theme::ORANGE, theme::PANEL);
            }
        }

        // ---- PARTY ----
        {
            tui::Canvas inner = tui::panel(root.sub(yParty, xCenter, PARTY_H, centerW), "PARTY");
            const int slotW = inner.w() / PARTY_SLOTS;
            int cursorSlot = -1;
            for (int i = 0; i < (int)characters.size() && i < PARTY_SLOTS; i++) {
                if (!characters[i]) continue;
                CardState state = CardState::Idle;
                if (allyTurn && allies.count(i)) {
                    state = CardState::Target;
                    cursorSlot = i;
                }
                partyCard(inner.sub(1, i * slotW, CARD_H, slotW - 1), characters[i].get(), i,
                          active == characters[i].get(), state);
            }

            if (cursorSlot >= 0) {
                targetCursor(inner, 1, 2 + cursorSlot * slotW, CARD_H, slotW - 1,
                             theme::ORANGE, theme::PANEL);
            }
            
        }

        // ---- ACTION BAR ----
        {
            tui::Canvas bar = root.sub(yAction, xCenter, ACTION_H, centerW);
            bar.fill(theme::PANEL);
            if (allyTurn) {
                int x = 2;
                for (int i = 0; i < (int)buttons.size(); i++) {
                    const std::string label = " " + std::get<0>(buttons[i]) + " ";
                    if (abilityHighlight == i) x += bar.text(1, x, label, theme::ON_GOLD, theme::GOLD, NCSTYLE_BOLD);
                    else                       x += bar.text(1, x, label, theme::TEXT, theme::CARD, NCSTYLE_NONE);
                    x += 2;
                }
                bar.text(1, 10, std::to_string(activeCursor()), theme::TEXT, theme::CARD, NCSTYLE_NONE);

                // "SKILL POINTS  ◆ ◆ ◆ ◇ ◇  3/5", right-aligned
                std::string count = std::to_string(session.getSkillPoints()) + "/" + std::to_string(MAX_SP);   // TODO: real skill points
                int xe = bar.w() - 2 - tui::width(count);
                bar.text(1, xe, count, theme::TEXT, NCSTYLE_BOLD);
                xe -= 2 + (MAX_SP * 2 - 1);
                for (int i = 0; i < MAX_SP; i++) {
                    bar.text(1, xe + i * 2, i < session.getSkillPoints() ? "◆" : "◇", i < DEMO_SP ? theme::GOLD : theme::FAINT);
                }
                bar.textRight(1, xe - 2, "SKILL POINTS", theme::FAINT);
            } else {
                int x = 2 + bar.text(1, 2, "● ", theme::GOLD);
                x += bar.text(1, x, labelOf(combatant), theme::TEXT, NCSTYLE_BOLD);
                bar.text(1, x, " · enemy is taking turn...", theme::MUTED);
                bar.textRight(1, bar.w() - 2, "⏎ continue", theme::FAINT);
            }
        }

        // ---- LOG ----
        drawLog(root.sub(yLog, xCenter, contentH + 1 - yLog, centerW), logStart);

        // ---- TARGET (or the acting enemy) ----
        {
            const int targetH = ENEMY_H + 1 + PARTY_H;
            tui::Canvas area = root.sub(1, xRight, targetH, RIGHT_W);

            if (allyTurn) {
                tui::Canvas inner = tui::panel(area, "TARGET", std::to_string(targets.size()) + " IN RANGE",
                                               theme::CYAN);
                // Show the slot under the cursor, or the nearest one that's hit.
                int primary = targets.count(cursor) ? cursor : -1;
                if (primary < 0 && !targets.empty()) primary = *std::min_element(targets.begin(), targets.end());

                if (primary < 0) {
                    inner.paragraph(1, 0, inner.w(), 3, "No enemy in range. Move the cursor with ← →.",
                                    theme::FAINT);
                } else {
                    Enemy* target = currentWave[primary].get();
                    enemyDetail(inner, target, labelOf(target), primary, theme::CYAN);

                    // Everyone the ability would hit, in slot order.
                    std::vector<int> hit(targets.begin(), targets.end());
                    std::sort(hit.begin(), hit.end());
                    int row = 13;
                    inner.text(row, 0, "◆ ", theme::GOLD);
                    inner.text(row, 2, "IN RANGE", theme::MUTED, NCSTYLE_BOLD);
                    for (int slot : hit) {
                        if (++row >= inner.h()) break;
                        Enemy* e = currentWave[slot].get();
                        inner.text(row, 0, "▲", slot == cursor ? theme::CYAN : theme::FAINT);
                        inner.text(row, 2, labelOf(e), slot == cursor ? theme::TEXT : theme::MUTED);
                        inner.textRight(row, inner.w(), e->getId(), theme::FAINT);
                    }
                }
            } else if (enemy) {
                tui::Canvas inner = tui::panel(area, "ACTING", "ENEMY TURN", theme::GOLD);
                enemyDetail(inner, enemy, labelOf(enemy), slotOf(enemy), theme::GOLD);
            } else {
                tui::panel(area, "ACTING");
            }
        }

        // ---- ABILITY INFORMATION ----
        {
            tui::Canvas area = root.sub(yAction, xRight, contentH + 1 - yAction, RIGHT_W);
            if (character) {
                Ability* info = nullptr;
                AbilityType type = std::get<1>(buttons[abilityHighlight]);
                switch (type) {
                    case AbilityType::Basic:    info = character->getBasicInfo(); break;
                    case AbilityType::Skill:    info = character->getSkillInfo(); break;
                    case AbilityType::Ultimate:
                    case AbilityType::EnemySkill:
                    case AbilityType::EnemyUltimate:
                        break;
                }

                std::string title = upper(std::string(magic_enum::enum_name(type)));
                if (info) {
                    title += " · " + upper(info->printScope());
                    const Element elem = info->getElement();
                    tui::Canvas inner = tui::panel(area, title, theme::elementTag(elem), theme::element(elem));
                    inner.text(1, 0, info->getName(), theme::element(elem), NCSTYLE_BOLD);
                    inner.text(2, 0, character->getName() + " · " + info->printElement(), theme::MUTED);
                    const int room = inner.h() - 4 - (abilityInvoked ? 2 : 0);
                    inner.paragraph(4, 0, inner.w(), room, info->getDescription(), theme::TEXT);
                } else {
                    tui::Canvas inner = tui::panel(area, title);
                    inner.text(1, 0, "Not available yet.", theme::FAINT, NCSTYLE_ITALIC);
                }
            } else {
                tui::Canvas inner = tui::panel(area, "ENEMY TURN");
                inner.text(1, 0, labelOf(combatant), theme::TEXT, NCSTYLE_BOLD);
                inner.paragraph(2, 0, inner.w(), 2, "is taking its turn.", theme::MUTED);
                inner.text(4, 0, "Press ⏎ to continue.", theme::FAINT);
            }
            if (abilityInvoked) {
                root.text(root.h() - 3, xRight + 2, "✓ Ability invoked", theme::GREEN, theme::PANEL, NCSTYLE_BOLD);
            }
        }

        // ---- Key hints ----
        tui::Canvas hintRow = root.sub(root.h() - 1, 0, 1, root.w());
        if (allyTurn) {
            tui::hints(hintRow, {{"←→", "target"}, {"Q", "basic"}, {"E", "skill"}, {"⏎", "confirm"}},
                       "ctrl+c quit");
        } else {
            tui::hints(hintRow, {{"⏎", "continue"}}, "ctrl+c quit");
        }

        tui::render();
    };

    draw(combatant, abilityHighlight, cursor);

    // Each character loop
    while (!endTurn) {
        uint32_t ch = tui::readKey();

        // implement dedicated function characterChoice()
        switch(ch) {
            case NCKEY_RIGHT: {
                int& c = activeCursor();
                c = std::min(c + 1, std::max(0, targetGroup == Target::ENEMY ? lastEnemySlot : lastAllySlot));
                break;
            }
            case NCKEY_LEFT: {
                int& c = activeCursor();
                c = std::max(0, c - 1);
                break;
            }
            case 'Q':
            case 'q':
                ability = character->getBasicInfo();
                targetGroup = ability->getTarget();
                abilityHighlight = 0;
                break;
            case 'E':
            case 'e':
                ability = character->getSkillInfo();
                targetGroup = ability->getTarget();
                abilityHighlight = 1;
                break;
            // The enter key pressed
            case NCKEY_ENTER: {
                abilityInvoked = true;
                Character* targetAlly;
                if (targetGroup == Target::ENEMY) {
                    targetAlly = nullptr;
                } else targetAlly = characters[allyCursor].get();
                
                BattleContext battleContext = {
                    character, targetAlly, currentWave, characters, targets
                };
                tui::logBreak();   // each action's messages start on a new LOG line
                if (turn == CombatantTurn::ALLY) {
                    switch (abilityHighlight) {
                        case 0:
                            character->performBasic(battleContext);
                            ability = character->getBasicInfo();
                            session.modifySkillPoints(ability->getSpPrice());
                            break;
                        case 1:
                            character->performSkill(battleContext);
                            ability = character->getSkillInfo();
                            session.modifySkillPoints(ability->getSpPrice());                            
                            break;
                    }
                }

                endTurn = true;
                break;
            }
        }
        draw(combatant, abilityHighlight, cursor);
    }

}

void BattleUI::displayWin() {
    std::cout<< "do nothing";
}

void BattleUI::endWindow() {
    screen.release();
};
