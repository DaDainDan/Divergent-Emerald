#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Spell Chain lowers the target's Sp. Def on its second consecutive hit")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_SPELL_CHAIN); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPELL_CHAIN); }
        TURN { MOVE(player, MOVE_SPELL_CHAIN); }
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE - 1);
    }
}
