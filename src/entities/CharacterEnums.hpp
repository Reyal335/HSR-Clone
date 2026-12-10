#pragma once

enum class AbilityType {
    Basic,
    Skill,
    Ultimate,
    EnemyUltimate
};

enum class Element {
    Fire,
    Physical,
    Imaginary,
    Ice,
    Lightning,
    Wind,
    Quantum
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