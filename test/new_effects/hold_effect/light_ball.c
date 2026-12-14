#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Light Ball keeps its holder's paralysis at 3 turns once it runs low")
{
    GIVEN {
        ASSUME(gItemsInfo[ITEM_LIGHT_BALL].holdEffect == HOLD_EFFECT_LIGHT_BALL);
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_KEEN_EYE); Item(ITEM_LIGHT_BALL); Moves(MOVE_CELEBRATE); }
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
        TURN {}
        TURN {}
    } SCENE {
        MESSAGE("Wobbuffet is paralyzed, so it may be unable to move!");
        MESSAGE("Wobbuffet couldn't move because it's paralyzed!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        MESSAGE("Wobbuffet couldn't move because it's paralyzed!");
        NONE_OF {
            MESSAGE("Wobbuffet couldn't move because it's paralyzed!");
            MESSAGE("Wobbuffet's paralysis subsided!");
        }
    } THEN {
        EXPECT(player->status1 & STATUS1_PARALYSIS);
    }
}
