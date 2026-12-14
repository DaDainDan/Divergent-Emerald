#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_IMPRISON) == EFFECT_IMPRISON);
}

SINGLE_BATTLE_TEST("Aroma Veil lets the user select moves sealed by Imprison")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); Moves(MOVE_IMPRISON, MOVE_POUND); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Ability(ABILITY_AROMA_VEIL); Moves(MOVE_POUND, MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_IMPRISON); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(opponent, MOVE_POUND); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_IMPRISON, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_POUND, opponent);
    }
}

SINGLE_BATTLE_TEST("Imprison still seals moves of Pokémon without Aroma Veil")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); Moves(MOVE_IMPRISON, MOVE_POUND); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Moves(MOVE_POUND, MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_IMPRISON); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(opponent, MOVE_POUND, allowed: FALSE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_IMPRISON, player);
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_POUND, opponent);
    }
}

DOUBLE_BATTLE_TEST("Aroma Veil lets the user's ally select moves sealed by Imprison")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); Moves(MOVE_IMPRISON, MOVE_POUND); }
        PLAYER(SPECIES_WYNAUT) { Speed(90); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Ability(ABILITY_AROMA_VEIL); }
        OPPONENT(SPECIES_WYNAUT) { Speed(40); Moves(MOVE_POUND, MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_IMPRISON); MOVE(opponentRight, MOVE_CELEBRATE); }
        TURN { MOVE(opponentRight, MOVE_POUND, target: playerLeft); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_IMPRISON, playerLeft);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_POUND, opponentRight);
    }
}

SINGLE_BATTLE_TEST("Imprison from an Infiltrator user still seals moves of Pokémon with Aroma Veil")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); Ability(ABILITY_INFILTRATOR); Moves(MOVE_IMPRISON, MOVE_POUND); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Ability(ABILITY_AROMA_VEIL); Moves(MOVE_POUND, MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_IMPRISON); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(opponent, MOVE_POUND, allowed: FALSE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_IMPRISON, player);
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_POUND, opponent);
    }
}
