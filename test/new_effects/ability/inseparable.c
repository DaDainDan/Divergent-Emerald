#include "global.h"
#include "test/battle.h"

// InseparableAbilities(a, b) sets the Illumise partner's ability (a) and the Volbeat partner's ability (b).

SINGLE_BATTLE_TEST("Inseparable has Competitive when the Volbeat partner had it")
{
    GIVEN {
        ASSUME_STAT_CHANGE(MOVE_SWORDS_DANCE, attack: +2);
        PLAYER(SPECIES_FIREFLY_DUO) { InseparableAbilities(ABILITY_TINTED_LENS, ABILITY_COMPETITIVE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SWORDS_DANCE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SWORDS_DANCE, opponent);
        ABILITY_POPUP(player, ABILITY_COMPETITIVE);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Inseparable has Aroma Veil when the Illumise partner had it")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_TAUNT) == EFFECT_TAUNT);
        PLAYER(SPECIES_FIREFLY_DUO) { InseparableAbilities(ABILITY_AROMA_VEIL, ABILITY_CRAFTY); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_TAUNT); }
    } SCENE {
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_TAUNT, opponent);
        ABILITY_POPUP(player, ABILITY_AROMA_VEIL);
    }
}

SINGLE_BATTLE_TEST("Inseparable has Conductor when the Volbeat partner had it", s16 damage)
{
    enum Ability volbeatAbility;
    PARAMETRIZE { volbeatAbility = ABILITY_CRAFTY; }
    PARAMETRIZE { volbeatAbility = ABILITY_CONDUCTOR; }
    GIVEN {
        ASSUME(GetMoveType(MOVE_THUNDER_SHOCK) == TYPE_ELECTRIC);
        PLAYER(SPECIES_FIREFLY_DUO) { InseparableAbilities(ABILITY_TINTED_LENS, volbeatAbility); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_THUNDER_SHOCK); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.5), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Inseparable has Tinted Lens when the Illumise partner had it", s16 damage)
{
    enum Ability illumiseAbility;
    PARAMETRIZE { illumiseAbility = ABILITY_AROMA_VEIL; }
    PARAMETRIZE { illumiseAbility = ABILITY_TINTED_LENS; }
    GIVEN {
        ASSUME(GetMoveType(MOVE_BUG_BITE) == TYPE_BUG);
        ASSUME(GetSpeciesType(SPECIES_KLINK, 0) == TYPE_STEEL);
        ASSUME(GetSpeciesType(SPECIES_KLINK, 1) == TYPE_STEEL);
        ASSUME(GetTypeModifier(TYPE_BUG, TYPE_STEEL) < UQ_4_12(1.0));
        PLAYER(SPECIES_FIREFLY_DUO) { InseparableAbilities(illumiseAbility, ABILITY_CRAFTY); }
        OPPONENT(SPECIES_KLINK);
    } WHEN {
        TURN { MOVE(player, MOVE_BUG_BITE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.6), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Inseparable has Own Tempo when the Illumise partner had it")
{
    enum Ability illumiseAbility;
    PARAMETRIZE { illumiseAbility = ABILITY_TINTED_LENS; }
    PARAMETRIZE { illumiseAbility = ABILITY_OWN_TEMPO; }
    GIVEN {
        ASSUME(GetMovePriority(MOVE_QUICK_ATTACK) > 0);
        PLAYER(SPECIES_FIREFLY_DUO) { Speed(1); InseparableAbilities(illumiseAbility, ABILITY_CRAFTY); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_QUICK_ATTACK); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        if (illumiseAbility == ABILITY_OWN_TEMPO)
        {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_QUICK_ATTACK, player);
        }
        else
        {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_QUICK_ATTACK, player);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        }
    }
}

SINGLE_BATTLE_TEST("Inseparable has Crafty when the Volbeat partner had it")
{
    PASSES_RANDOMLY(90, 100, RNG_ACCURACY);
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_EGG_BOMB) == 75);
        PLAYER(SPECIES_FIREFLY_DUO) { InseparableAbilities(ABILITY_TINTED_LENS, ABILITY_CRAFTY); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_EGG_BOMB); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EGG_BOMB, player);
    }
}

SINGLE_BATTLE_TEST("Inseparable's abilities are all suppressed by Neutralizing Gas")
{
    GIVEN {
        ASSUME_STAT_CHANGE(MOVE_SWORDS_DANCE, attack: +2);
        PLAYER(SPECIES_FIREFLY_DUO) { InseparableAbilities(ABILITY_TINTED_LENS, ABILITY_COMPETITIVE); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_NEUTRALIZING_GAS); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SWORDS_DANCE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SWORDS_DANCE, opponent);
        NOT ABILITY_POPUP(player, ABILITY_COMPETITIVE);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Mold Breaker ignores Inseparable's breakable abilities unless it holds an Ability Shield")
{
    enum Item item;
    PARAMETRIZE { item = ITEM_NONE; }
    PARAMETRIZE { item = ITEM_ABILITY_SHIELD; }
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_TAUNT) == EFFECT_TAUNT);
        ASSUME(gAbilitiesInfo[ABILITY_AROMA_VEIL].breakable);
        ASSUME(gItemsInfo[ITEM_ABILITY_SHIELD].holdEffect == HOLD_EFFECT_ABILITY_SHIELD);
        PLAYER(SPECIES_FIREFLY_DUO) { Item(item); InseparableAbilities(ABILITY_AROMA_VEIL, ABILITY_CRAFTY); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_MOLD_BREAKER); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_TAUNT); }
    } SCENE {
        if (item == ITEM_NONE)
        {
            NOT ABILITY_POPUP(player, ABILITY_AROMA_VEIL);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_TAUNT, opponent);
        }
        else
        {
            NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_TAUNT, opponent);
            ABILITY_POPUP(player, ABILITY_AROMA_VEIL);
        }
    }
}

SINGLE_BATTLE_TEST("Transform copies Inseparable's abilities")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_TRANSFORM) == EFFECT_TRANSFORM);
        ASSUME_STAT_CHANGE(MOVE_SWORDS_DANCE, attack: +2);
        // Celebrate slots need to match
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE, MOVE_TRANSFORM); }
        OPPONENT(SPECIES_FIREFLY_DUO) { Moves(MOVE_CELEBRATE, MOVE_SWORDS_DANCE); InseparableAbilities(ABILITY_TINTED_LENS, ABILITY_COMPETITIVE); }
    } WHEN {
        TURN { MOVE(player, MOVE_TRANSFORM); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_SWORDS_DANCE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TRANSFORM, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SWORDS_DANCE, opponent);
        ABILITY_POPUP(player, ABILITY_COMPETITIVE);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
    }
}
