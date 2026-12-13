#pragma once
#include <cstddef>

enum class AbilityType {
    Basic,
    Skill,
    Ultimate,
    EnemySkill,
    EnemyUltimate
};

enum class EntityType {
    Ally,
    Enemy
};

enum class Element : std::size_t {
    Fire,
    Physical,
    Imaginary,
    Ice,
    Lightning,
    Wind,
    Quantum,
    Count
};

enum class Path {
    Destruction,
    Hunt,
    Remembrance,
    Preservation,
    Erudition,
    Harmony,
    Nihility,
    Abundance,
    Elation
};

enum class Scope {
    Single,
    Blast,
    Bounce,
    Enhance,
    Charge,
    Support,
    Impair,
    Restore,
    Defense,
    Summon,
    AOE
};

enum class Target {
    ALLY,
    ENEMY
};

enum class CombatantTurn {
    ALLY,
    ENEMY
};