#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Ice Beam lowers the target's Speed when the user isn't Ice-type")
{
    GIVEN {
        ASSUME(GetSpeciesType(SPECIES_WOBBUFFET, 0) != TYPE_ICE);
        ASSUME(GetSpeciesType(SPECIES_WOBBUFFET, 1) != TYPE_ICE);
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_ICE_BEAM); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_ICE_BEAM); }
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 1);
    }
}
