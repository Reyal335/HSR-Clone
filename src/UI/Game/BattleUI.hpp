#pragma once
#include "../Window.hpp"
#include "../../gameplay/Session.hpp"
#include <string>
#include <vector>
#include <unordered_set>
#include "../../entities/CharacterEnums.hpp"
#include "../../entities/Combatant.hpp"

enum class CombatantTurn;

class BattleUI : public Window {
private:
    static constexpr int TURN_W   = 22;
    static constexpr int MAIN_W   = 104;
    static constexpr int ENEMY_H  = 9;
    static constexpr int PARTY_H  = 9;
    static constexpr int ACTION_H = 3;
    static constexpr int TOTAL_H  = ENEMY_H + PARTY_H + ACTION_H;
    Session& session;   // owned by the caller; must outlive this BattleUI
    WINDOW* turnwin  = newwin(TOTAL_H,  TURN_W,      0,                         0);
    WINDOW* enemywin  = newwin(ENEMY_H,  MAIN_W,      0,                    TURN_W);
    WINDOW* partywin  = newwin(PARTY_H,  MAIN_W,      ENEMY_H,              TURN_W);
    WINDOW* actionwin = newwin(ACTION_H, MAIN_W,      ENEMY_H + PARTY_H,    TURN_W);
    WINDOW* descwin   = newwin(TOTAL_H,  TURN_W + 10, 0,           TURN_W + MAIN_W);
    std::vector<std::tuple<std::string, AbilityType>> buttons = {
        {"[Q] Basic", AbilityType::Basic},
        {"[E] Skill", AbilityType::Skill},
        {"[R] Ultimate", AbilityType::Ultimate}
    };

public:
    BattleUI(Session& session_) : session(session_) {};

    void characterTurn();
    void endWindow();
    void battleWin(Combatant* entity, int& highlight, int& target, bool& endTurn, 
        Ability* ability, std::unordered_set<int>& targets, bool& abilityInvoked, CombatantTurn& turn);
    void displayWin() override;
};