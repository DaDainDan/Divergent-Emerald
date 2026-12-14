#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Flame Orb keeps its holder's burn from running out")
{
    GIVEN {
        ASSUME(gItemsInfo[ITEM_FLAME_ORB].holdEffect == HOLD_EFFECT_FLAME_ORB);
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(160); HP(160); Ability(ABILITY_KEEN_EYE); Item(ITEM_FLAME_ORB); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_KEEN_EYE); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        MESSAGE("Wobbuffet was burned!");
        NONE_OF { MESSAGE("The fire burning Wobbuffet went out!"); }
    } THEN {
        EXPECT(player->status1 & STATUS1_BURN);
        EXPECT_EQ(player->hp, 160 - 7 * 20);
    }
}
