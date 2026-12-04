#pragma once

// Color pairs for the stat bars. Pairs 1-7 are taken by the Element colors.
enum BarColor : short {
    BAR_HP_HIGH = 8,
    BAR_HP_MID,
    BAR_HP_LOW,
    BAR_ENEMY_HP,
    BAR_TOUGHNESS,
    BAR_ENERGY,
    BAR_ENERGY_FULL,
};

void initializeColors();