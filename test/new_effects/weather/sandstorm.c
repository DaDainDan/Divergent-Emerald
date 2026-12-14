#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Sandstorm restores 1/16 of max HP to Rock-type Pokémon at the end of the turn")
{
    GIVEN {
        ASSUME(GetSpeciesType(SPECIES_SUDOWOODO, 0) == TYPE_ROCK);
        PLAYER(SPECIES_SUDOWOODO) { Ability(ABILITY_STURDY); MaxHP(160); HP(80); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_SANDSTORM); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SANDSTORM); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SANDSTORM, opponent);
        HP_BAR(player, damage: -10);
    } THEN {
        EXPECT_EQ(player->hp, 90);
    }
}
