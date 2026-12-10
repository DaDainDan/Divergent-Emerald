#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_BUG_OUT) == EFFECT_BUG_OUT);
    ASSUME(GetMoveTarget(MOVE_BUG_OUT) == TARGET_SELECTED);
    ASSUME(GetMovePriority(MOVE_BUG_OUT) > 0);
}

SINGLE_BATTLE_TEST("Bug Out flinches the target and switches the user out")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_BUG_OUT); SEND_OUT(player, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BUG_OUT, player);
        MESSAGE("The opposing Wobbuffet flinched!");
        SEND_IN_MESSAGE("Wynaut");
    } THEN {
        EXPECT_EQ(player->species, SPECIES_WYNAUT);
    }
}

SINGLE_BATTLE_TEST("Bug Out fails and doesn't switch the user out if the target already moved")
{
    GIVEN {
        ASSUME(GetMovePriority(MOVE_PROTECT) > GetMovePriority(MOVE_BUG_OUT));
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_PROTECT); MOVE(player, MOVE_BUG_OUT); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PROTECT, opponent);
        MESSAGE("Wobbuffet used Bug Out!");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_BUG_OUT, player);
        MESSAGE("But it failed!");
    } THEN {
        EXPECT_EQ(player->species, SPECIES_WOBBUFFET);
    }
}

SINGLE_BATTLE_TEST("Bug Out still switches the user out if an ability prevents the flinch")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_INNER_FOCUS; }
    PARAMETRIZE { ability = ABILITY_GUTS; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); }
    } WHEN {
        TURN { MOVE(player, MOVE_BUG_OUT); SEND_OUT(player, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BUG_OUT, player);
        ABILITY_POPUP(opponent, ability);
        NOT MESSAGE("The opposing Wobbuffet flinched!");
        SEND_IN_MESSAGE("Wynaut");
    } THEN {
        EXPECT_EQ(player->species, SPECIES_WYNAUT);
    }
}

SINGLE_BATTLE_TEST("Bug Out flinches the target through a Substitute and switches the user out")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_SUBSTITUTE) == EFFECT_SUBSTITUTE);
        ASSUME(MoveIgnoresSubstitute(MOVE_BUG_OUT));
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SUBSTITUTE); }
        TURN { MOVE(player, MOVE_BUG_OUT); SEND_OUT(player, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SUBSTITUTE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BUG_OUT, player);
        MESSAGE("The opposing Wobbuffet flinched!");
        SEND_IN_MESSAGE("Wynaut");
    } THEN {
        EXPECT_EQ(player->species, SPECIES_WYNAUT);
    }
}

SINGLE_BATTLE_TEST("Bug Out still flinches the target if the user has nothing to switch into")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_BUG_OUT); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BUG_OUT, player);
        MESSAGE("The opposing Wobbuffet flinched!");
    } THEN {
        EXPECT_EQ(player->species, SPECIES_WOBBUFFET);
    }
}

SINGLE_BATTLE_TEST("Bug Out reflected by Magic Coat switches the Magic Coat user out instead")
{
    GIVEN {
        ASSUME(GetMovePriority(MOVE_MAGIC_COAT) > GetMovePriority(MOVE_BUG_OUT));
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(opponent, MOVE_MAGIC_COAT); MOVE(player, MOVE_BUG_OUT); SEND_OUT(opponent, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_MAGIC_COAT, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BUG_OUT, opponent);
        NONE_OF {
            MESSAGE("But it failed!");
            MESSAGE("Wobbuffet flinched!");
        }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_WOBBUFFET);
        EXPECT_EQ(opponent->species, SPECIES_WYNAUT);
    }
}

SINGLE_BATTLE_TEST("Bug Out reflected by Magic Bounce switches the Magic Bounce user out instead")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_ESPEON) { Ability(ABILITY_MAGIC_BOUNCE); }
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(player, MOVE_BUG_OUT); SEND_OUT(opponent, 1); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_MAGIC_BOUNCE);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BUG_OUT, opponent);
        NONE_OF {
            MESSAGE("But it failed!");
            MESSAGE("Wobbuffet flinched!");
        }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_WOBBUFFET);
        EXPECT_EQ(opponent->species, SPECIES_WYNAUT);
    }
}
