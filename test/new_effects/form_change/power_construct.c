#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Power Construct Zygarde becomes Complete Zygarde at the end of a turn above 75% HP")
{
    GIVEN {
        PLAYER(SPECIES_ZYGARDE) { Ability(ABILITY_POWER_CONSTRUCT); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_POWER_CONSTRUCT);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_POWER_CONSTRUCT, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_ZYGARDE_COMPLETE);
    }
}

SINGLE_BATTLE_TEST("Power Construct Zygarde becomes 10% Zygarde at the end of a turn at or below 25% HP")
{
    GIVEN {
        PLAYER(SPECIES_ZYGARDE) { Ability(ABILITY_POWER_CONSTRUCT); HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_ZYGARDE_10_POWER_CONSTRUCT);
    }
}

SINGLE_BATTLE_TEST("Power Construct Zygarde returns to its 50% form after battle")
{
    bool32 lowHp;
    PARAMETRIZE { lowHp = FALSE; } // Complete
    PARAMETRIZE { lowHp = TRUE; }  // 10%

    GIVEN {
        PLAYER(SPECIES_ZYGARDE) { Ability(ABILITY_POWER_CONSTRUCT); if (lowHp) HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_NE(player->species, SPECIES_ZYGARDE);
        EXPECT_EQ(GetMonData(&PLAYER_PARTY[0], MON_DATA_SPECIES), SPECIES_ZYGARDE);
    }
}

SINGLE_BATTLE_TEST("Aura Break Zygarde doesn't change form")
{
    bool32 lowHp;
    PARAMETRIZE { lowHp = FALSE; }
    PARAMETRIZE { lowHp = TRUE; }

    GIVEN {
        PLAYER(SPECIES_ZYGARDE) { Ability(ABILITY_AURA_BREAK); if (lowHp) HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_ZYGARDE);
    }
}
