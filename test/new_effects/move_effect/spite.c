#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Spite's message shows PP losses of 10 or more")
{
    GIVEN {
        ASSUME(GetMovePP(MOVE_CELEBRATE) == 40);
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); Moves(MOVE_SPITE, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_SPITE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SPITE, player);
        MESSAGE("The opposing Wobbuffet lost 20 PP from Celebrate!");
    }
}
