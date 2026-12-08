#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveCategory(MOVE_SWIFT) == DAMAGE_CATEGORY_SPECIAL);
    ASSUME(GetMoveAdditionalEffectCount(MOVE_SWIFT) == 0);
    ASSUME(GetMoveEffect(MOVE_ETERNABEAM) == EFFECT_OHKO);
}

SINGLE_BATTLE_TEST("Eternatus changes into Eternamax at the end of the turn it reaches 6 stockpiles")
{
    GIVEN {
        PLAYER(SPECIES_ETERNATUS) { Ability(ABILITY_ENERGY_SINK); Moves(MOVE_HYPER_BEAM, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        for (u32 j = 0; j < 6; j++)
            TURN { MOVE(opponent, MOVE_SWIFT); }
    } SCENE {
        MESSAGE("Eternatus stockpiled 5!");
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        MESSAGE("Eternatus stockpiled 6!");
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_ETERNATUS_ETERNAMAX);
        EXPECT_EQ(player->moves[0], MOVE_ETERNABEAM);
        EXPECT_EQ(GetMonData(&PLAYER_PARTY[0], MON_DATA_MOVE1), MOVE_HYPER_BEAM);
        EXPECT(player->volatiles.stockpileCounter == 0);
    }
}

SINGLE_BATTLE_TEST("Eternabeam changes Eternamax back into Eternatus and restores Hyper Beam")
{
    GIVEN {
        PLAYER(SPECIES_ETERNATUS) { Ability(ABILITY_ENERGY_SINK); Moves(MOVE_HYPER_BEAM, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        for (u32 j = 0; j < 6; j++)
            TURN { MOVE(opponent, MOVE_SWIFT); }
        // The test runner picks moves from the party, where this slot is still Hyper Beam
        TURN { MOVE(player, MOVE_HYPER_BEAM); SEND_OUT(opponent, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ETERNABEAM, player);
        MESSAGE("The opposing Wobbuffet fainted!");
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_ETERNATUS);
        EXPECT_EQ(player->moves[0], MOVE_HYPER_BEAM);
        EXPECT_EQ(player->pp[0], GetMovePP(MOVE_HYPER_BEAM));
    }
}
