#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Stakeout's damage boost grows from 1x to 1.5x over 5 turns")
{
    s16 firstHit, sixthHit;

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_STAKEOUT); Moves(MOVE_SCRATCH, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        HP_BAR(opponent, captureDamage: &firstHit);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        HP_BAR(opponent, captureDamage: &sixthHit);
    } THEN {
        EXPECT_MUL_EQ(firstHit, Q_4_12(1.5), sixthHit);
    }
}
