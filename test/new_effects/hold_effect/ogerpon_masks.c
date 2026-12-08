#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(gItemsInfo[ITEM_WELLSPRING_MASK].holdEffect == HOLD_EFFECT_WELLSPRING_MASK);
    ASSUME(gItemsInfo[ITEM_HEARTHFLAME_MASK].holdEffect == HOLD_EFFECT_HEARTHFLAME_MASK);
    ASSUME(gItemsInfo[ITEM_CORNERSTONE_MASK].holdEffect == HOLD_EFFECT_CORNERSTONE_MASK);
}

SINGLE_BATTLE_TEST("Wellspring Mask restores 1/16 of Ogerpon's max HP at the end of the turn, but not other Pokémon's")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_OGERPON_WELLSPRING; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; }
    GIVEN {
        PLAYER(species) { Item(ITEM_WELLSPRING_MASK); HP(1); MaxHP(160); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
    } SCENE {
        if (species == SPECIES_OGERPON_WELLSPRING)
            HP_BAR(player, damage: -10);
        else
            NOT HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Hearthflame Mask raises Ogerpon's critical hit ratio by 2 stages, but not other Pokémon's")
{
    enum Species species;
    u32 passes, trials;
    PARAMETRIZE { species = SPECIES_OGERPON_HEARTHFLAME; passes = 1; trials = 4; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET;           passes = 1; trials = 16; }
    PASSES_RANDOMLY(passes, trials, RNG_CRITICAL_HIT);
    GIVEN {
        WITH_CONFIG(B_CRIT_CHANCE, GEN_6);
        ASSUME(GetMoveCriticalHitStage(MOVE_TACKLE) == 0);
        PLAYER(species) { Item(ITEM_HEARTHFLAME_MASK); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
        MESSAGE("A critical hit!");
    }
}

SINGLE_BATTLE_TEST("Cornerstone Mask raises Ogerpon's Defense by 20%, but not other Pokémon's", s16 damage)
{
    enum Species species;
    enum Item item;
    PARAMETRIZE { species = SPECIES_OGERPON_CORNERSTONE; item = ITEM_NONE; }
    PARAMETRIZE { species = SPECIES_OGERPON_CORNERSTONE; item = ITEM_CORNERSTONE_MASK; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET;           item = ITEM_NONE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET;           item = ITEM_CORNERSTONE_MASK; }
    GIVEN {
        ASSUME(GetMoveCategory(MOVE_SCRATCH) == DAMAGE_CATEGORY_PHYSICAL);
        PLAYER(species) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[1].damage, Q_4_12(1.2), results[0].damage);
        EXPECT_EQ(results[2].damage, results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Cornerstone Mask lowers Ogerpon's Speed by 40%, but not other Pokémon's")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_OGERPON_CORNERSTONE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; }
    GIVEN {
        PLAYER(species) { Item(ITEM_CORNERSTONE_MASK); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(80); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        if (species == SPECIES_OGERPON_CORNERSTONE)
        {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        }
        else
        {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        }
    }
}
