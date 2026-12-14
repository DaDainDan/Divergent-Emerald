#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Snack becomes Leftovers after restoring HP when its holder is hit")
{
    GIVEN {
        ASSUME(gItemsInfo[ITEM_SNACK].holdEffect == HOLD_EFFECT_SNACK);
        ASSUME(GetMoveEffect(MOVE_SUPER_FANG) == EFFECT_FIXED_PERCENT_DAMAGE);
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(100); HP(80); Item(ITEM_SNACK); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_SUPER_FANG); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SUPER_FANG); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SUPER_FANG, opponent);
        MESSAGE("Wobbuffet's SNACK became LEFTOVERS!");
    } THEN {
        EXPECT_EQ(player->item, ITEM_LEFTOVERS);
    }
}
