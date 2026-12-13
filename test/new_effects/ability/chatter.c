#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Chatter can copy a sound move immediately after it was used and allow the user of Chatter to still use its move")
{
    GIVEN {
        ASSUME(IsSoundMove(MOVE_HYPER_VOICE));
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_CHATOT) { Ability(ABILITY_CHATTER); }
    } WHEN {
        TURN { MOVE(player, MOVE_HYPER_VOICE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_HYPER_VOICE, player);
        HP_BAR(opponent);
        ABILITY_POPUP(opponent, ABILITY_CHATTER);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_HYPER_VOICE, opponent);
        HP_BAR(player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent); // Same turn
    }
}

SINGLE_BATTLE_TEST("Chatter doesn't copy dance moves and Dancer doesn't copy sound moves")
{
    u32 ability, move;

    PARAMETRIZE { ability = ABILITY_CHATTER; move = MOVE_DRAGON_DANCE; }
    PARAMETRIZE { ability = ABILITY_DANCER;  move = MOVE_GROWL; }

    GIVEN {
        ASSUME(IsDanceMove(MOVE_DRAGON_DANCE) && !IsSoundMove(MOVE_DRAGON_DANCE));
        ASSUME(IsSoundMove(MOVE_GROWL) && !IsDanceMove(MOVE_GROWL));
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_CHATOT) { Ability(ability); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        NONE_OF {
            ABILITY_POPUP(opponent, ability);
            ANIMATION(ANIM_TYPE_MOVE, move, opponent);
        }
    }
}

DOUBLE_BATTLE_TEST("Dancer and Chatter both copy a move that is a dance and a sound move")
{
    GIVEN {
        WITH_CONFIG(B_DANCER_ORDER, GEN_9);
        ASSUME(IsDanceMove(MOVE_CLANGOROUS_SOUL));
        ASSUME(IsSoundMove(MOVE_CLANGOROUS_SOUL));
        PLAYER(SPECIES_WOBBUFFET) { Speed(50); }
        PLAYER(SPECIES_WYNAUT) { Speed(40); }
        OPPONENT(SPECIES_ORICORIO) { Ability(ABILITY_DANCER); Speed(20); }
        OPPONENT(SPECIES_CHATOT) { Ability(ABILITY_CHATTER); Speed(10); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_CLANGOROUS_SOUL); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CLANGOROUS_SOUL, playerLeft);
        ABILITY_POPUP(opponentLeft, ABILITY_DANCER);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CLANGOROUS_SOUL, opponentLeft);
        ABILITY_POPUP(opponentRight, ABILITY_CHATTER);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CLANGOROUS_SOUL, opponentRight);
    }
}

DOUBLE_BATTLE_TEST("Chatter doesn't activate if the original move was blocked by Soundproof")
{
    GIVEN {
        ASSUME(IsSoundMove(MOVE_CONFIDE));
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_CHATOT) { Ability(ABILITY_CHATTER); }
        OPPONENT(SPECIES_EXPLOUD) { Ability(ABILITY_SOUNDPROOF); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_CONFIDE, target: opponentRight); }
    } SCENE {
        ABILITY_POPUP(opponentRight, ABILITY_SOUNDPROOF);
        NONE_OF {
            ABILITY_POPUP(opponentLeft, ABILITY_CHATTER);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_CONFIDE, opponentLeft);
        }
    }
}

SINGLE_BATTLE_TEST("Chatter tries to copy a sound move but fails if it's under Throat Chop's effect")
{
    GIVEN {
        ASSUME(IsSoundMove(MOVE_GROWL));
        ASSUME(MoveHasAdditionalEffect(MOVE_THROAT_CHOP, MOVE_EFFECT_THROAT_CHOP) == TRUE);
        PLAYER(SPECIES_WOBBUFFET) { Speed(30); }
        OPPONENT(SPECIES_CHATOT) { Ability(ABILITY_CHATTER); Speed(10); }
    } WHEN {
        TURN { MOVE(player, MOVE_THROAT_CHOP); }
        TURN { MOVE(player, MOVE_GROWL); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_THROAT_CHOP, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_GROWL, player);
        ABILITY_POPUP(opponent, ABILITY_CHATTER);
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_GROWL, opponent);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Chatter-called Uproar doesn't lock the user of Chatter into Uproar")
{
    GIVEN {
        ASSUME(IsSoundMove(MOVE_UPROAR));
        ASSUME(MoveHasAdditionalEffectSelf(MOVE_UPROAR, MOVE_EFFECT_UPROAR));
        ASSUME(GetItemHoldEffect(ITEM_COVERT_CLOAK) == HOLD_EFFECT_COVERT_CLOAK);
        PLAYER(SPECIES_WOBBUFFET) { Speed(10); }
        // Covert Cloak blocks Uproar's flinch
        OPPONENT(SPECIES_CHATOT) { Ability(ABILITY_CHATTER); Speed(30); Item(ITEM_COVERT_CLOAK); }
    } WHEN {
        TURN { MOVE(player, MOVE_UPROAR); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_UPROAR, player);
        ABILITY_POPUP(opponent, ABILITY_CHATTER);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_UPROAR, opponent);
    } THEN {
        EXPECT(player->volatiles.multipleTurns);
        EXPECT(!opponent->volatiles.multipleTurns);
        EXPECT(opponent->volatiles.uproarTurns == 0);
    }
}

SINGLE_BATTLE_TEST("Chatter-called Parting Shot switches the user of Chatter out")
{
    GIVEN {
        ASSUME(IsSoundMove(MOVE_PARTING_SHOT));
        ASSUME(GetMoveEffect(MOVE_PARTING_SHOT) == EFFECT_PARTING_SHOT);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_CHATOT) { Ability(ABILITY_CHATTER); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_PARTING_SHOT); SEND_OUT(player, 1); SEND_OUT(opponent, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PARTING_SHOT, player);
        SEND_IN_MESSAGE("Wynaut");
        ABILITY_POPUP(opponent, ABILITY_CHATTER);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PARTING_SHOT, opponent);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_WYNAUT);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(opponent->species, SPECIES_WOBBUFFET);
    }
}
