#include "global.h"
#include "test/battle.h"

DOUBLE_BATTLE_TEST("Spotlight makes the target's foes attack the target")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(40); Ability(ABILITY_KEEN_EYE); Moves(MOVE_SPOTLIGHT); }
        PLAYER(SPECIES_WYNAUT) { Speed(30); Ability(ABILITY_KEEN_EYE); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(20); Moves(MOVE_SCRATCH); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(10); Moves(MOVE_SCRATCH); }
    } WHEN {
        TURN {
            MOVE(playerLeft, MOVE_SPOTLIGHT, target: playerRight);
            MOVE(playerRight, MOVE_CELEBRATE);
            MOVE(opponentLeft, MOVE_SCRATCH, target: playerLeft);
            MOVE(opponentRight, MOVE_SCRATCH, target: playerLeft);
        }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SPOTLIGHT, playerLeft);
        MESSAGE("Wynaut became the center of attention!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponentLeft);
        HP_BAR(playerRight);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponentRight);
        HP_BAR(playerRight);
    } THEN {
        EXPECT_EQ(playerLeft->hp, playerLeft->maxHP);
    }
}
