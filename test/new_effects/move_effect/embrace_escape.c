#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_EMBRACE_ESCAPE) == EFFECT_EMBRACE_ESCAPE);
    ASSUME(GetMoveTarget(MOVE_EMBRACE_ESCAPE) == TARGET_ALLY);
}

DOUBLE_BATTLE_TEST("Embrace Escape heals the ally by half its max HP and switches it out")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT) { MaxHP(100); HP(1); }
        PLAYER(SPECIES_CHANSEY);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_EMBRACE_ESCAPE); SEND_OUT(playerRight, 2); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EMBRACE_ESCAPE, playerLeft);
        HP_BAR(playerRight, damage: -50);
        MESSAGE("Wynaut's HP was restored.");
        MESSAGE("Go! Chansey!");
    } THEN {
        EXPECT_EQ(playerRight->species, SPECIES_CHANSEY);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HP), 51);
    }
}

DOUBLE_BATTLE_TEST("Embrace Escape switches out an ally at full HP without healing it")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        PLAYER(SPECIES_CHANSEY);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_EMBRACE_ESCAPE); SEND_OUT(playerRight, 2); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EMBRACE_ESCAPE, playerLeft);
        NONE_OF {
            HP_BAR(playerRight);
            MESSAGE("Wynaut's HP was restored.");
        }
        MESSAGE("Go! Chansey!");
    } THEN {
        EXPECT_EQ(playerRight->species, SPECIES_CHANSEY);
    }
}

DOUBLE_BATTLE_TEST("Embrace Escape still heals the ally when it has nothing to switch into")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT) { MaxHP(100); HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_EMBRACE_ESCAPE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EMBRACE_ESCAPE, playerLeft);
        HP_BAR(playerRight, damage: -50);
        MESSAGE("Wynaut's HP was restored.");
        NOT MESSAGE("But it failed!");
    } THEN {
        EXPECT_EQ(playerRight->species, SPECIES_WYNAUT);
        EXPECT_EQ(playerRight->hp, 51);
    }
}

DOUBLE_BATTLE_TEST("Embrace Escape fails before animating if the ally is at full HP and has nothing to switch into")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_EMBRACE_ESCAPE); }
    } SCENE {
        MESSAGE("Wobbuffet used Embrace Escape!");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_EMBRACE_ESCAPE, playerLeft);
        MESSAGE("But it failed!");
    }
}

SINGLE_BATTLE_TEST("Embrace Escape fails without an ally and doesn't affect the user")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(100); HP(1); }
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_EMBRACE_ESCAPE); }
    } SCENE {
        MESSAGE("Wobbuffet used Embrace Escape!");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_EMBRACE_ESCAPE, player);
        MESSAGE("But it failed!");
    } THEN {
        EXPECT_EQ(player->species, SPECIES_WOBBUFFET);
        EXPECT_EQ(player->hp, 1);
    }
}

DOUBLE_BATTLE_TEST("Embrace Escape heals a rooted ally but doesn't switch it out")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_INGRAIN) == EFFECT_INGRAIN);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT) { MaxHP(100); HP(1); }
        PLAYER(SPECIES_CHANSEY);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerRight, MOVE_INGRAIN); }
        TURN { MOVE(playerLeft, MOVE_EMBRACE_ESCAPE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_INGRAIN, playerRight);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EMBRACE_ESCAPE, playerLeft);
        HP_BAR(playerRight, damage: -50);
        MESSAGE("Wynaut's HP was restored.");
        MESSAGE("Wynaut is anchored in place with its roots!");
        NOT MESSAGE("Go! Chansey!");
    } THEN {
        EXPECT_EQ(playerRight->species, SPECIES_WYNAUT);
    }
}

DOUBLE_BATTLE_TEST("Embrace Escape fails before animating if the ally is rooted and at full HP")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_INGRAIN) == EFFECT_INGRAIN);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        PLAYER(SPECIES_CHANSEY);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerRight, MOVE_INGRAIN); }
        TURN { MOVE(playerLeft, MOVE_EMBRACE_ESCAPE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_INGRAIN, playerRight);
        MESSAGE("Wobbuffet used Embrace Escape!");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_EMBRACE_ESCAPE, playerLeft);
        MESSAGE("Wynaut is anchored in place with its roots!");
    } THEN {
        EXPECT_EQ(playerRight->species, SPECIES_WYNAUT);
    }
}

DOUBLE_BATTLE_TEST("Embrace Escape still switches out a Heal Blocked ally without healing it")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_HEAL_BLOCK) == EFFECT_HEAL_BLOCK);
        ASSUME(GetMoveTarget(MOVE_HEAL_BLOCK) == TARGET_BOTH);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT) { MaxHP(100); HP(1); }
        PLAYER(SPECIES_CHANSEY);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_HEAL_BLOCK); MOVE(playerLeft, MOVE_EMBRACE_ESCAPE); SEND_OUT(playerRight, 2); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_HEAL_BLOCK, opponentLeft);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EMBRACE_ESCAPE, playerLeft);
        NONE_OF {
            HP_BAR(playerRight);
            MESSAGE("Wynaut's HP was restored.");
        }
        MESSAGE("Go! Chansey!");
    } THEN {
        EXPECT_EQ(playerRight->species, SPECIES_CHANSEY);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HP), 1);
    }
}

DOUBLE_BATTLE_TEST("Embrace Escape isn't blocked by abilities that prevent phazing")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_SUCTION_CUPS; }
    PARAMETRIZE { ability = ABILITY_GUARD_DOG; }
    PARAMETRIZE { ability = ABILITY_STICKY_HOLD; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT) { Ability(ability); }
        PLAYER(SPECIES_CHANSEY);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_EMBRACE_ESCAPE); SEND_OUT(playerRight, 2); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EMBRACE_ESCAPE, playerLeft);
        NOT ABILITY_POPUP(playerRight, ability);
        MESSAGE("Go! Chansey!");
    } THEN {
        EXPECT_EQ(playerRight->species, SPECIES_CHANSEY);
    }
}

DOUBLE_BATTLE_TEST("Embrace Escape lets the opposing trainer switch its ally out")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT) { MaxHP(100); HP(1); }
        OPPONENT(SPECIES_CHANSEY);
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_EMBRACE_ESCAPE); SEND_OUT(opponentRight, 2); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EMBRACE_ESCAPE, opponentLeft);
        HP_BAR(opponentRight, damage: -50);
    } THEN {
        EXPECT_EQ(opponentRight->species, SPECIES_CHANSEY);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][1], MON_DATA_HP), 51);
    }
}
