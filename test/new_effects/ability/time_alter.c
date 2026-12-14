#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Time Alter's Trick Room lasts 7 turns in singles when it starts mid-battle")
{
    u32 turnsAfter, j;
    PARAMETRIZE { turnsAfter = 5; }
    PARAMETRIZE { turnsAfter = 6; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_WYNAUT) { Ability(ABILITY_TIME_ALTER); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { SWITCH(player, 1); }
        for (j = 0; j < turnsAfter; j++)
            TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_TIME_ALTER);
        if (turnsAfter == 6)
            MESSAGE("The twisted dimensions returned to normal!");
        else
            NOT MESSAGE("The twisted dimensions returned to normal!");
    }
}
