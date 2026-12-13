#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Origin of Sky summons strong winds and adds the Wind type")
{
    GIVEN {
        PLAYER(SPECIES_RAYQUAZA) { Ability(ABILITY_ORIGIN_OF_SKY); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ORIGIN_OF_SKY);
        MESSAGE("Rayquaza is one with the heavens, summoning heavy winds!");
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_STRONG_WINDS);
        EXPECT(player->types[2] == TYPE_WIND);
    }
}

SINGLE_BATTLE_TEST("Origin of Sky adds the Wind type when strong winds are already active")
{
    GIVEN {
        PLAYER(SPECIES_RAYQUAZA) { Ability(ABILITY_ORIGIN_OF_SKY); Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_DELTA_STREAM); Speed(2); }
    } WHEN {
        TURN { }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ORIGIN_OF_SKY);
        NOT MESSAGE("Rayquaza is one with the heavens, summoning heavy winds!");
        MESSAGE("Rayquaza is one with the heavens!");
    } THEN {
        EXPECT(player->types[2] == TYPE_WIND);
    }
}

SINGLE_BATTLE_TEST("Origin of Sky still adds the Wind type when primal weather blocks its winds")
{
    GIVEN {
        PLAYER(SPECIES_RAYQUAZA) { Ability(ABILITY_ORIGIN_OF_SKY); Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_DESOLATE_LAND); Speed(2); }
    } WHEN {
        TURN { }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ORIGIN_OF_SKY);
        MESSAGE("The extremely harsh sunlight was not lessened at all!");
        MESSAGE("Rayquaza is one with the heavens!");
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_SUN_PRIMAL);
        EXPECT(player->types[2] == TYPE_WIND);
    }
}

SINGLE_BATTLE_TEST("Origin of Sky's Wind moves get regular STAB on mono-type Rayquaza", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_TELEPATHY; }
    PARAMETRIZE { ability = ABILITY_ORIGIN_OF_SKY; }
    GIVEN {
        ASSUME(GetMoveType(MOVE_AIR_CUTTER) == TYPE_WIND);
        ASSUME(GetSpeciesType(SPECIES_RAYQUAZA, 0) == TYPE_DRAGON);
        ASSUME(GetSpeciesType(SPECIES_RAYQUAZA, 1) == TYPE_DRAGON);
        PLAYER(SPECIES_RAYQUAZA) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_AIR_CUTTER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_AIR_CUTTER, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        // 1.5x STAB from the added Wind type, 1.3x from strong winds
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.95), results[1].damage);
    }
}
