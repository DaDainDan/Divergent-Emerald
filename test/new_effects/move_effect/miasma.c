#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_MIASMA) == EFFECT_PROTECT);
    ASSUME(MoveMakesContact(MOVE_TACKLE));
}

SINGLE_BATTLE_TEST("Miasma lowers the Attack of a contact attacker holding Protective Pads")
{
    GIVEN {
        ASSUME(GetItemHoldEffect(ITEM_PROTECTIVE_PADS) == HOLD_EFFECT_PROTECTIVE_PADS);
        PLAYER(SPECIES_GEODUDE) { Ability(ABILITY_STURDY); Item(ITEM_PROTECTIVE_PADS); }
        OPPONENT(SPECIES_GEODUDE) { Ability(ABILITY_STURDY); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_MIASMA); MOVE(player, MOVE_TACKLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_MIASMA, opponent);
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
    } THEN {
        EXPECT_LT(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Miasma doesn't lower the Attack of a Long Reach attacker")
{
    GIVEN {
        PLAYER(SPECIES_GEODUDE) { Ability(ABILITY_LONG_REACH); }
        OPPONENT(SPECIES_GEODUDE) { Ability(ABILITY_STURDY); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_MIASMA); MOVE(player, MOVE_TACKLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_MIASMA, opponent);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}
