#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Promise: Mono-types receive bonus STAB damage", s16 damage)
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_TYPHLOSION; }
    PARAMETRIZE { species = SPECIES_MAGMORTAR; }
    GIVEN {
        PLAYER(species) { SpAttack(100); Ability(ABILITY_TELEPATHY); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_FLAMETHROWER); }
    } SCENE {
        if (species == SPECIES_TYPHLOSION)
            MESSAGE("Typhlosion used Flamethrower!");
        else
            MESSAGE("Magmortar used Flamethrower!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FLAMETHROWER, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.166666), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Promise: Mono-types STAB bonus stacks with Adaptability", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_MAGIC_BOUNCE; }
    PARAMETRIZE { ability = ABILITY_ADAPTABILITY; }
    GIVEN {
        PLAYER(SPECIES_KADABRA) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TK); }
    } SCENE {
        MESSAGE("Kadabra used TK!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TK, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.285714), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Promise: Mono-types receive bonus STAB on sub-type moves", s16 damage)
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_TENTACRUEL; }
    PARAMETRIZE { species = SPECIES_SEAKING; }
    GIVEN {
        ASSUME(GetMoveType(MOVE_AQUA_CUTTER) == TYPE_WATER);
        ASSUME(GetSpeciesType(SPECIES_TENTACRUEL, 0) == TYPE_OCEAN);
        ASSUME(GetSpeciesType(SPECIES_TENTACRUEL, 1) != TYPE_OCEAN);
        ASSUME(GetSpeciesType(SPECIES_SEAKING, 0) == TYPE_OCEAN);
        ASSUME(GetSpeciesType(SPECIES_SEAKING, 1) == TYPE_OCEAN);
        PLAYER(species) { SpAttack(100); Ability(ABILITY_TELEPATHY); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_AQUA_CUTTER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_AQUA_CUTTER, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.166666), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Promise: Eternal gives STAB to other types without the mono-type bonus", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_TELEPATHY; }
    PARAMETRIZE { ability = ABILITY_ETERNAL; }
    GIVEN {
        ASSUME(GetMoveType(MOVE_SWIFT) == TYPE_FAIRY);
        ASSUME(GetSpeciesType(SPECIES_ARCEUS_NORMAL, 0) == TYPE_NORMAL);
        ASSUME(GetSpeciesType(SPECIES_ARCEUS_NORMAL, 1) == TYPE_NORMAL);
        PLAYER(SPECIES_ARCEUS_NORMAL) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SWIFT); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SWIFT, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.5), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Promise: A type added by an ability doesn't receive the mono-type bonus", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_TELEPATHY; }
    PARAMETRIZE { ability = ABILITY_KUSANAGI; }
    GIVEN {
        ASSUME(GetMoveType(MOVE_AIR_CUTTER) == TYPE_WIND);
        ASSUME(GetSpeciesType(SPECIES_SALAMENCE, 0) == TYPE_DRAGON);
        ASSUME(GetSpeciesType(SPECIES_SALAMENCE, 1) == TYPE_DRAGON);
        PLAYER(SPECIES_SALAMENCE) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_AIR_CUTTER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_AIR_CUTTER, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.5), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Promise: Mono-types receive bonus partial STAB", s16 damage)
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_VAPOREON; }
    PARAMETRIZE { species = SPECIES_CORPHISH; }
    GIVEN {
        ASSUME(GetMoveType(MOVE_ICE_BEAM) == TYPE_ICE);
        ASSUME(GetSpeciesType(SPECIES_VAPOREON, 0) == TYPE_WATER);
        ASSUME(GetSpeciesType(SPECIES_VAPOREON, 1) != TYPE_WATER);
        ASSUME(GetSpeciesType(SPECIES_CORPHISH, 0) == TYPE_WATER);
        ASSUME(GetSpeciesType(SPECIES_CORPHISH, 1) == TYPE_WATER);
        PLAYER(species) { SpAttack(100); Ability(ABILITY_TELEPATHY); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_ICE_BEAM); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ICE_BEAM, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.1), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Promise: Libero gives partial STAB to non-STAB moves", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_TELEPATHY; }
    PARAMETRIZE { ability = ABILITY_LIBERO; }
    GIVEN {
        ASSUME(GetMoveType(MOVE_SWIFT) == TYPE_FAIRY);
        ASSUME(GetSpeciesType(SPECIES_CINDERACE, 0) == TYPE_FIRE);
        ASSUME(GetSpeciesType(SPECIES_CINDERACE, 1) == TYPE_FIRE);
        PLAYER(SPECIES_CINDERACE) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SWIFT); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SWIFT, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.25), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Promise: Libero keeps the mono-type partial STAB bonus", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_TELEPATHY; }
    PARAMETRIZE { ability = ABILITY_LIBERO; }
    GIVEN {
        ASSUME(GetMoveType(MOVE_ICE_BEAM) == TYPE_ICE);
        ASSUME(GetSpeciesType(SPECIES_CORPHISH, 0) == TYPE_WATER);
        ASSUME(GetSpeciesType(SPECIES_CORPHISH, 1) == TYPE_WATER);
        PLAYER(SPECIES_CORPHISH) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_ICE_BEAM); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ICE_BEAM, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}
