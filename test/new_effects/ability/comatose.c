#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Comatose restores 1/8 of max HP at the end of the turn")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_COMATOSE); MaxHP(160); HP(80); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        ABILITY_POPUP(player, ABILITY_COMATOSE);
        HP_BAR(player, damage: -20);
        MESSAGE("Wobbuffet slept and restored its HP!");
    } THEN {
        EXPECT_EQ(player->hp, 100);
    }
}
