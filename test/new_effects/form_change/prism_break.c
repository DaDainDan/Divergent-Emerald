#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_PRISM_BREAK) == EFFECT_PRISM_BREAK);
    ASSUME(GetMoveEffect(MOVE_LIGHT_THAT_BURNS_THE_SKY) == EFFECT_OHKO);
}

SINGLE_BATTLE_TEST("Prism Break used twice changes Dusk Mane Necrozma into Ultra Necrozma")
{
    GIVEN {
        PLAYER(SPECIES_NECROZMA_DUSK_MANE) { Moves(MOVE_PRISM_BREAK, MOVE_PHOTON_GEYSER); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_PRISM_BREAK); }
        TURN { MOVE(player, MOVE_PRISM_BREAK); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PRISM_BREAK, player);
        MESSAGE("Necrozma's Prism Armor is starting to crack!");
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PRISM_BREAK, player);
        MESSAGE("Necrozma's Prism Armor shattered!");
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_NECROZMA_ULTRA);
    }
}

SINGLE_BATTLE_TEST("Ultra Necrozma's Photon Geyser becomes Light That Burns the Sky in battle only")
{
    GIVEN {
        PLAYER(SPECIES_NECROZMA_DUSK_MANE) { Moves(MOVE_PRISM_BREAK, MOVE_PHOTON_GEYSER); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_PRISM_BREAK); }
        TURN { MOVE(player, MOVE_PRISM_BREAK); }
    } THEN {
        EXPECT_EQ(player->moves[1], MOVE_LIGHT_THAT_BURNS_THE_SKY);
        EXPECT_EQ(GetMonData(&PLAYER_PARTY[0], MON_DATA_MOVE2), MOVE_PHOTON_GEYSER);
    }
}

SINGLE_BATTLE_TEST("Ultra Necrozma keeps Light That Burns the Sky after switching out and back in")
{
    GIVEN {
        PLAYER(SPECIES_NECROZMA_DUSK_MANE) { Moves(MOVE_PRISM_BREAK, MOVE_PHOTON_GEYSER); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_PRISM_BREAK); }
        TURN { MOVE(player, MOVE_PRISM_BREAK); }
        TURN { SWITCH(player, 1); }
        TURN { SWITCH(player, 0); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_NECROZMA_ULTRA);
        EXPECT_EQ(player->moves[1], MOVE_LIGHT_THAT_BURNS_THE_SKY);
    }
}

SINGLE_BATTLE_TEST("Light That Burns the Sky KOs and changes Ultra Necrozma back, restoring Photon Geyser")
{
    GIVEN {
        PLAYER(SPECIES_NECROZMA_DUSK_MANE) { Moves(MOVE_PRISM_BREAK, MOVE_PHOTON_GEYSER); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_PRISM_BREAK); }
        TURN { MOVE(player, MOVE_PRISM_BREAK); }
        // The party still has Photon Geyser in this slot; in battle it holds Light That Burns the Sky
        TURN { MOVE(player, MOVE_PHOTON_GEYSER); SEND_OUT(opponent, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LIGHT_THAT_BURNS_THE_SKY, player);
        MESSAGE("The opposing Wobbuffet fainted!");
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_NECROZMA_DUSK_MANE);
        EXPECT_EQ(player->moves[1], MOVE_PHOTON_GEYSER);
        EXPECT_EQ(player->pp[1], GetMovePP(MOVE_PHOTON_GEYSER));
    }
}

SINGLE_BATTLE_TEST("Grudge on Light That Burns the Sky doesn't drain Photon Geyser's PP")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_GRUDGE) == EFFECT_GRUDGE);
        PLAYER(SPECIES_NECROZMA_DUSK_MANE) { Moves(MOVE_PRISM_BREAK, MOVE_PHOTON_GEYSER); Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_PRISM_BREAK); }
        TURN { MOVE(player, MOVE_PRISM_BREAK); }
        TURN { MOVE(opponent, MOVE_GRUDGE); MOVE(player, MOVE_PHOTON_GEYSER); SEND_OUT(opponent, 1); }
    } SCENE {
        MESSAGE("The opposing Wobbuffet used Grudge!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LIGHT_THAT_BURNS_THE_SKY, player);
        MESSAGE("Necrozma lost all of Empyrean Power's PP due to the grudge!");
        MESSAGE("The opposing Wobbuffet fainted!");
    } THEN {
        EXPECT_EQ(player->species, SPECIES_NECROZMA_DUSK_MANE);
        EXPECT_EQ(player->pp[1], GetMovePP(MOVE_PHOTON_GEYSER));
        EXPECT_EQ(GetMonData(&PLAYER_PARTY[0], MON_DATA_PP2), GetMovePP(MOVE_PHOTON_GEYSER));
    }
}
