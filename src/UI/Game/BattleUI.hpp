#pragma once
#include "../Window.hpp"
#include "../../gameplay/Session.hpp"
#include <string>
#include <vector>
#include <unordered_set>
#include "../../entities/CharacterEnums.hpp"
#include "../../entities/Combatant.hpp"

enum class CombatantTurn;
enum class Target;

class BattleUI : public Window {
private:
    Session& session;   // owned by the caller; must outlive this BattleUI
    tui::Screen screen;
    size_t logStart = tui::logCount();   // the LOG panel shows output from this battle only
    int allyCursor = 0;   // party slot under the cursor for ally-targeting abilities; the enemy cursor is battleWin's `target`
    std::vector<std::tuple<std::string, AbilityType>> buttons = {
        {"[Q] Basic", AbilityType::Basic},
        {"[E] Skill", AbilityType::Skill},
        {"[R] Ultimate", AbilityType::Ultimate}
    };

public:
    BattleUI(Session& session_) : session(session_) {};

    void characterTurn();
    void endWindow();
    void battleWin(Combatant* entity, int& highlight, int& target, bool& endTurn, AllyAbility* ability, std::unordered_set<int>& targets, 
        std::unordered_set<int>& allies, Target& targetGroup, bool& abilityInvoked, CombatantTurn& turn, Session& session);
    void displayWin() override;
};
