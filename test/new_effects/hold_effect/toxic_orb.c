#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Toxic Orb poisons with 1 counter and adds 1 every turn after")
{
    s16 secondTurn, thirdTurn;

    GIVEN {
        ASSUME(gItemsInfo[ITEM_TOXIC_ORB].holdEffect == HOLD_EFFECT_TOXIC_ORB);
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(160); HP(160); Item(ITEM_TOXIC_ORB); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        MESSAGE("Wobbuffet was poisoned!");
        HP_BAR(player, captureDamage: &secondTurn);
        MESSAGE("Wobbuffet's poisoning intensified!");
        HP_BAR(player, captureDamage: &thirdTurn);
    } THEN {
        EXPECT_EQ(secondTurn, 10);
        EXPECT_EQ(thirdTurn, 20);
    }
}
