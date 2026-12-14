#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Sun deals 1/16 of max HP to Ice-type Pokémon at the end of the turn")
{
    GIVEN {
        ASSUME(GetSpeciesType(SPECIES_SNORUNT, 0) == TYPE_ICE);
        ASSUME(GetSpeciesType(SPECIES_SNORUNT, 1) == TYPE_ICE);
        PLAYER(SPECIES_SNORUNT) { Ability(ABILITY_INNER_FOCUS); MaxHP(160); HP(160); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_SUNNY_DAY); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SUNNY_DAY); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SUNNY_DAY, opponent);
        HP_BAR(player, damage: 10);
    } THEN {
        EXPECT_EQ(player->hp, 150);
    }
}
