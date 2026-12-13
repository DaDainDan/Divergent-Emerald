#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Origin of Land boosts STAB like Adaptability", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_TELEPATHY; }
    PARAMETRIZE { ability = ABILITY_ORIGIN_OF_LAND; }
    GIVEN {
        ASSUME(GetMoveType(MOVE_MIGHTY_CLEAVE) == TYPE_ROCK);
        ASSUME(GetSpeciesType(SPECIES_GROUDON, 0) == TYPE_ROCK);
        ASSUME(GetSpeciesType(SPECIES_GROUDON, 1) == TYPE_GROUND);
        PLAYER(SPECIES_GROUDON) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_MIGHTY_CLEAVE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_MIGHTY_CLEAVE, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.333333), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Origin of Land summons regular sun without a Red Orb")
{
    GIVEN {
        PLAYER(SPECIES_GROUDON) { Ability(ABILITY_ORIGIN_OF_LAND); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ORIGIN_OF_LAND);
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_SUN_NORMAL);
        EXPECT(!(gBattleWeather & B_WEATHER_SUN_PRIMAL));
    }
}

SINGLE_BATTLE_TEST("Origin of Land's sun can be replaced by Origin of Sky")
{
    GIVEN {
        PLAYER(SPECIES_RAYQUAZA) { Ability(ABILITY_ORIGIN_OF_SKY); Speed(1); }
        OPPONENT(SPECIES_GROUDON) { Ability(ABILITY_ORIGIN_OF_LAND); Speed(2); }
    } WHEN {
        TURN { }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_ORIGIN_OF_LAND);
        ABILITY_POPUP(player, ABILITY_ORIGIN_OF_SKY);
        MESSAGE("Rayquaza is one with the heavens, summoning heavy winds!");
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_STRONG_WINDS);
        EXPECT(!(gBattleWeather & B_WEATHER_SUN));
    }
}
