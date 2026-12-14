#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Ice Body frostbites the attacker on contact")
{
    GIVEN {
        ASSUME(MoveMakesContact(MOVE_SCRATCH));
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_SCRATCH); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_ICE_BODY); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ABILITY_POPUP(opponent, ABILITY_ICE_BODY);
    } THEN {
        EXPECT(player->status1 & STATUS1_FROSTBITE);
        EXPECT(!(player->status1 & STATUS1_BURN));
    }
}
