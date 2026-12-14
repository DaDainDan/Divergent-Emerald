#include "global.h"
#include "test/battle.h"

DOUBLE_BATTLE_TEST("Follow Me makes only the target foe attack the user")
{
    GIVEN {
        ASSUME(GetMoveTarget(MOVE_FOLLOW_ME) == TARGET_OPPONENT);
        PLAYER(SPECIES_WOBBUFFET) { Speed(40); Ability(ABILITY_KEEN_EYE); Moves(MOVE_FOLLOW_ME); }
        PLAYER(SPECIES_WYNAUT) { Speed(30); Ability(ABILITY_KEEN_EYE); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(20); Moves(MOVE_SCRATCH); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(10); Moves(MOVE_SCRATCH); }
    } WHEN {
        TURN {
            MOVE(playerLeft, MOVE_FOLLOW_ME, target: opponentLeft);
            MOVE(playerRight, MOVE_CELEBRATE);
            MOVE(opponentLeft, MOVE_SCRATCH, target: playerRight);
            MOVE(opponentRight, MOVE_SCRATCH, target: playerRight);
        }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FOLLOW_ME, playerLeft);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponentLeft);
        HP_BAR(playerLeft);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponentRight);
        HP_BAR(playerRight);
    }
}
