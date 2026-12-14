#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Superior prevents burn damage")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_SUPERIOR); Status1(STATUS1_BURN); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_KEEN_EYE); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN {}
    } SCENE {
        NONE_OF {
            MESSAGE("Wobbuffet was hurt by its burn!");
            HP_BAR(player);
        }
    }
}

SINGLE_BATTLE_TEST("Superior prevents Stealth Rock damage")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_STEALTH_ROCK) == EFFECT_STEALTH_ROCK);
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_KEEN_EYE); Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_WYNAUT) { Ability(ABILITY_SUPERIOR); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_KEEN_EYE); Moves(MOVE_STEALTH_ROCK); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_STEALTH_ROCK); }
        TURN { SWITCH(player, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_STEALTH_ROCK, opponent);
        NONE_OF { HP_BAR(player); }
    }
}
