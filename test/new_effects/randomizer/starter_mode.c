#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "randomizer.h"
#include "starter_choose.h"
#include "test/test.h"

#if RANDOMIZER_AVAILABLE == TRUE

static void SetStarterRandomizer(enum RandomizerSpeciesMode mode, enum RandomizerStarterTier tier, bool32 threeStage)
{
    FlagSet(RANDOMIZER_FLAG_STARTERS);
    VarSet(RANDOMIZER_VAR_MON_MODE, mode);
    VarSet(RANDOMIZER_VAR_STARTER_TIER, tier);
    if (threeStage)
        FlagSet(RANDOMIZER_FLAG_STARTER_THREE_STAGE);
    else
        FlagClear(RANDOMIZER_FLAG_STARTER_THREE_STAGE);
    PreloadRandomizationTables();
}

static void ExpectThreeDifferentFirstStages(void)
{
    for (u32 i = 0; i < 3; i++)
    {
        EXPECT_EQ(GetSpeciesPreEvolution(GetStarterPokemon(i)), SPECIES_NONE);
        for (u32 j = i + 1; j < 3; j++)
            EXPECT_NE(GetStarterPokemon(i), GetStarterPokemon(j));
    }
}

TEST("(Randomizer) Starters are vanilla while starter randomization is off")
{
    EXPECT_EQ(GetStarterPokemon(0), SPECIES_SNIVY);
    EXPECT_EQ(GetStarterPokemon(1), SPECIES_FENNEKIN);
    EXPECT_EQ(GetStarterPokemon(2), SPECIES_OSHAWOTT);
}

TEST("(Randomizer) Tier mode picks starters whose final stage matches the original's tier")
{
    static const u16 originals[] = {SPECIES_SNIVY, SPECIES_FENNEKIN, SPECIES_OSHAWOTT};

    SetStarterRandomizer(MON_RANDOM_TIER, STARTER_TIER_MATCH, FALSE);
    ExpectThreeDifferentFirstStages();
    for (u32 i = 0; i < 3; i++)
    {
        struct StarterCandidate starter = GetStarterCandidate(GetStarterPokemon(i));
        EXPECT_GE(starter.evoStages, 2);
        EXPECT(gSpeciesInfo[starter.strongestEvo].monTier == gSpeciesInfo[GetStarterCandidate(originals[i]).strongestEvo].monTier);
    }
}

TEST("(Randomizer) Similar BST mode picks starters whose final stage has a similar total to the original's")
{
    static const u16 originals[] = {SPECIES_SNIVY, SPECIES_FENNEKIN, SPECIES_OSHAWOTT};

    SetStarterRandomizer(MON_RANDOM_BST, STARTER_TIER_MATCH, FALSE);
    ExpectThreeDifferentFirstStages();
    for (u32 i = 0; i < 3; i++)
    {
        u32 total = GetOriginalBaseStatTotal(GetStarterCandidate(originals[i]).strongestEvo);
        struct StarterCandidate starter = GetStarterCandidate(GetStarterPokemon(i));
        EXPECT_GE(starter.evoStages, 2);
        EXPECT_GE(GetOriginalBaseStatTotal(starter.strongestEvo), (total * 1024 - total * 100) / 1024);
        EXPECT_LE(GetOriginalBaseStatTotal(starter.strongestEvo), (total * 1024 + total * 100) / 1024);
    }
}

TEST("(Randomizer) STARTER STAGES 3+ only picks families with at least three stages")
{
    enum RandomizerSpeciesMode mode;
    PARAMETRIZE { mode = MON_RANDOM; }
    PARAMETRIZE { mode = MON_RANDOM_TIER; }

    SetStarterRandomizer(mode, STARTER_TIER_MATCH, TRUE);
    ExpectThreeDifferentFirstStages();
    for (u32 i = 0; i < 3; i++)
        EXPECT_GE(GetStarterCandidate(GetStarterPokemon(i)).evoStages, 3);
}

TEST("(Randomizer) A forced starter tier picks families whose final stage is in that tier")
{
    enum RandomizerStarterTier tier;
    u32 expectedTier;
    PARAMETRIZE { tier = STARTER_TIER_EXOTIC;    expectedTier = EXOTIC_TIER; }
    PARAMETRIZE { tier = STARTER_TIER_REGAL;     expectedTier = REGAL_TIER; }
    PARAMETRIZE { tier = STARTER_TIER_LEGENDARY; expectedTier = LEGENDARY_TIER; }

    SetStarterRandomizer(MON_RANDOM, tier, FALSE);
    ExpectThreeDifferentFirstStages();
    for (u32 i = 0; i < 3; i++)
    {
        struct StarterCandidate starter = GetStarterCandidate(GetStarterPokemon(i));
        EXPECT(gSpeciesInfo[starter.strongestEvo].monTier == expectedTier);
        // Below Mythical, the family still has to evolve
        if (expectedTier < MYTHICAL_TIER)
            EXPECT_GE(starter.evoStages, 2);
    }
}

TEST("(Randomizer) Randomized starters are the same every time they're asked for")
{
    u16 first[3];

    SetStarterRandomizer(MON_RANDOM_TIER, STARTER_TIER_MATCH, FALSE);
    for (u32 i = 0; i < 3; i++)
        first[i] = GetStarterPokemon(i);
    for (u32 i = 0; i < 3; i++)
        EXPECT_EQ(GetStarterPokemon(i), first[i]);
    PreloadRandomizationTables();
    for (u32 i = 0; i < 3; i++)
        EXPECT_EQ(GetStarterPokemon(i), first[i]);
}

#endif // RANDOMIZER_AVAILABLE
