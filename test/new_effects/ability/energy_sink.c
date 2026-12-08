#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveCategory(MOVE_SWIFT) == DAMAGE_CATEGORY_SPECIAL);
    ASSUME(GetMoveAdditionalEffectCount(MOVE_SWIFT) == 0);
    ASSUME(GetMoveEffect(MOVE_STOCKPILE) == EFFECT_STOCKPILE);
    ASSUME(GetMoveEffect(MOVE_SWALLOW) == EFFECT_SWALLOW);
    ASSUME(GetMoveEffect(MOVE_SPIT_UP) == EFFECT_SPIT_UP);
    ASSUME(GetMoveEffect(MOVE_EXPEND) == EFFECT_EXPEND);
}

SINGLE_BATTLE_TEST("Energy Sink raises Sp. Atk and stockpiles when hit by a special move")
{
    GIVEN {
        PLAYER(SPECIES_GUZZLORD) { Ability(ABILITY_ENERGY_SINK); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SWIFT); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SWIFT, opponent);
        ABILITY_POPUP(player, ABILITY_ENERGY_SINK);
        MESSAGE("Guzzlord stockpiled 1!");
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 1);
        EXPECT(player->volatiles.stockpileCounter == 1);
        EXPECT(player->volatiles.stockpileSpAtk == 1);
    }
}

SINGLE_BATTLE_TEST("Energy Sink keeps stockpiling at max Sp. Atk, up to 6")
{
    GIVEN {
        PLAYER(SPECIES_GUZZLORD) { Ability(ABILITY_ENERGY_SINK); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SWIFT); }
        TURN { MOVE(opponent, MOVE_SWIFT); }
        TURN { MOVE(opponent, MOVE_SWIFT); }
        TURN { MOVE(opponent, MOVE_SWIFT); }
        TURN { MOVE(opponent, MOVE_SWIFT); }
        TURN { MOVE(opponent, MOVE_SWIFT); }
        TURN { MOVE(opponent, MOVE_SWIFT); }
    } SCENE {
        MESSAGE("Guzzlord stockpiled 3!");
        MESSAGE("Guzzlord stockpiled 4!");
        MESSAGE("Guzzlord stockpiled 5!");
        MESSAGE("Guzzlord stockpiled 6!");
        NOT MESSAGE("Guzzlord stockpiled 7!");
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPATK], MAX_STAT_STAGE);
        EXPECT(player->volatiles.stockpileCounter == 6);
        EXPECT(player->volatiles.stockpileSpAtk == MAX_STAT_STAGE - DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Energy Sink raises the Stockpile cap to 6")
{
    GIVEN {
        PLAYER(SPECIES_GUZZLORD) { Ability(ABILITY_ENERGY_SINK); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_STOCKPILE); }
        TURN { MOVE(player, MOVE_STOCKPILE); }
        TURN { MOVE(player, MOVE_STOCKPILE); }
        TURN { MOVE(player, MOVE_STOCKPILE); }
        TURN { MOVE(player, MOVE_STOCKPILE); }
        TURN { MOVE(player, MOVE_STOCKPILE); }
        TURN { MOVE(player, MOVE_STOCKPILE); }
    } SCENE {
        MESSAGE("Guzzlord stockpiled 6!");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_STOCKPILE, player);
        MESSAGE("But it failed!");
    } THEN {
        EXPECT(player->volatiles.stockpileCounter == 6);
    }
}

SINGLE_BATTLE_TEST("Swallow heals 25%, 1/3 or 50% with 1-3 stockpiles", s16 hpHeal)
{
    u32 count;
    PARAMETRIZE { count = 1; }
    PARAMETRIZE { count = 2; }
    PARAMETRIZE { count = 3; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { HP(1); MaxHP(600); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        for (u32 j = 0; j < count; j++)
            TURN { MOVE(player, MOVE_STOCKPILE); }
        TURN { MOVE(player, MOVE_SWALLOW); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SWALLOW, player);
        HP_BAR(player, captureDamage: &results[i].hpHeal);
    } FINALLY {
        EXPECT_EQ(results[0].hpHeal, -150);
        EXPECT_EQ(results[1].hpHeal, -200);
        EXPECT_EQ(results[2].hpHeal, -300);
    }
}

SINGLE_BATTLE_TEST("Swallow heals 75% with 6 stockpiles and keeps the stockpile and its defenses")
{
    GIVEN {
        PLAYER(SPECIES_GUZZLORD) { Ability(ABILITY_ENERGY_SINK); HP(1); MaxHP(400); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        for (u32 j = 0; j < 6; j++)
            TURN { MOVE(player, MOVE_STOCKPILE); }
        TURN { MOVE(player, MOVE_SWALLOW); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SWALLOW, player);
        HP_BAR(player, damage: -300);
        NOT MESSAGE("Guzzlord's stockpiled effect wore off!");
    } THEN {
        EXPECT(player->volatiles.stockpileCounter == 6);
        EXPECT_EQ(player->statStages[STAT_DEF], MAX_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPDEF], MAX_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Swallow at full HP fails without losing the stockpile")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_STOCKPILE); }
        TURN { MOVE(player, MOVE_SWALLOW); }
    } SCENE {
        MESSAGE("Wobbuffet used Swallow!");
        MESSAGE("But it failed!");
    } THEN {
        EXPECT(player->volatiles.stockpileCounter == 1);
    }
}

SINGLE_BATTLE_TEST("Spit Up's power is 50 / 100 / 150 / 175 / 200 / 225 with 1-6 stockpiles", s16 damage)
{
    u32 count;
    PARAMETRIZE { count = 1; }
    PARAMETRIZE { count = 2; }
    PARAMETRIZE { count = 3; }
    PARAMETRIZE { count = 4; }
    PARAMETRIZE { count = 5; }
    PARAMETRIZE { count = 6; }
    GIVEN {
        PLAYER(SPECIES_GUZZLORD) { Ability(ABILITY_ENERGY_SINK); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        for (u32 j = 0; j < count; j++)
            TURN { MOVE(player, MOVE_STOCKPILE); }
        TURN { MOVE(player, MOVE_SPIT_UP); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SPIT_UP, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(2.0), results[1].damage);
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(3.0), results[2].damage);
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(3.5), results[3].damage);
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(4.0), results[4].damage);
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(4.5), results[5].damage);
    }
}

SINGLE_BATTLE_TEST("Spit Up keeps the stockpile and its defenses")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_STOCKPILE); }
        TURN { MOVE(player, MOVE_SPIT_UP); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SPIT_UP, player);
        HP_BAR(opponent);
        NOT MESSAGE("Wobbuffet's stockpiled effect wore off!");
    } THEN {
        EXPECT(player->volatiles.stockpileCounter == 1);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Expend raises Attack, Sp. Atk and Speed by the stockpile count and removes Stockpile's defenses")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_STOCKPILE); }
        TURN { MOVE(player, MOVE_STOCKPILE); }
        TURN { MOVE(player, MOVE_EXPEND); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EXPEND, player);
        MESSAGE("Wobbuffet's stockpiled effect wore off!");
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE);
        EXPECT(player->volatiles.stockpileCounter == 0);
    }
}

SINGLE_BATTLE_TEST("Expend takes back Energy Sink's Sp. Atk and Stockpile's defenses, applying only the net changes")
{
    GIVEN {
        PLAYER(SPECIES_GUZZLORD) { Ability(ABILITY_ENERGY_SINK); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SWIFT); }
        TURN { MOVE(opponent, MOVE_SWIFT); }
        TURN { MOVE(player, MOVE_STOCKPILE); }
        TURN { MOVE(player, MOVE_EXPEND); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EXPEND, player);
        NOT MESSAGE("Guzzlord's Sp. Atk fell!");
        MESSAGE("Guzzlord's stockpiled effect wore off!");
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 3);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 3);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 3);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE);
        EXPECT(player->volatiles.stockpileCounter == 0);
        EXPECT(player->volatiles.stockpileSpAtk == 0);
    }
}
