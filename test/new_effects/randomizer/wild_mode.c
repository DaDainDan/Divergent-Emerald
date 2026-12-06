#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "randomizer.h"
#include "test/test.h"
#include "constants/maps.h"

#if RANDOMIZER_AVAILABLE == TRUE

static void SetWildRandomizer(enum RandomizerSpeciesMode mode, bool32 oneToOne)
{
    FlagSet(RANDOMIZER_FLAG_WILD_MON);
    if (oneToOne)
        FlagSet(RANDOMIZER_FLAG_WILD_ONE_TO_ONE);
    VarSet(RANDOMIZER_VAR_MON_MODE, mode);
    PreloadRandomizationTables();
}

static enum Species RandomizeRoute102Land(enum Species species, u32 slot)
{
    return RandomizeWildEncounter(species, MAP_NUM(MAP_ROUTE102), MAP_GROUP(MAP_ROUTE102), WILD_AREA_LAND, slot);
}

TEST("(Randomizer) 1-to-1 wild mode gives a species the same replacement in every encounter")
{
    enum RandomizerSpeciesMode mode;
    PARAMETRIZE { mode = MON_RANDOM; }
    PARAMETRIZE { mode = MON_RANDOM_TIER; }
    PARAMETRIZE { mode = MON_RANDOM_LEGEND_AWARE; }
    PARAMETRIZE { mode = MON_RANDOM_BST; }
    PARAMETRIZE { mode = MON_EVOLUTION; }

    SetWildRandomizer(mode, TRUE);
    enum Species woods = RandomizeWildEncounter(SPECIES_SEEDOT, MAP_NUM(MAP_PETALBURG_WOODS), MAP_GROUP(MAP_PETALBURG_WOODS), WILD_AREA_LAND, 0);
    for (u32 slot = 0; slot < NUM_LAND_MONS_ENCOUNTER_SLOTS; slot++)
        EXPECT_EQ(RandomizeRoute102Land(SPECIES_SEEDOT, slot), woods);
}

TEST("(Randomizer) Per-slot wild mode rolls each encounter slot separately")
{
    bool32 anyDifferent = FALSE;

    SetWildRandomizer(MON_RANDOM, FALSE);
    for (u32 slot = 1; slot < NUM_LAND_MONS_ENCOUNTER_SLOTS; slot++)
    {
        if (RandomizeRoute102Land(SPECIES_SEEDOT, slot) != RandomizeRoute102Land(SPECIES_SEEDOT, 0))
            anyDifferent = TRUE;
    }
    EXPECT(anyDifferent);
}

TEST("(Randomizer) 1-to-1 wild mode never gives two species the same replacement")
{
    static u16 sOriginalFor[RANDOMIZER_SPECIES_COUNT];
    enum RandomizerSpeciesMode mode;
    PARAMETRIZE { mode = MON_RANDOM; }
    PARAMETRIZE { mode = MON_RANDOM_TIER; }
    PARAMETRIZE { mode = MON_RANDOM_LEGEND_AWARE; }
    PARAMETRIZE { mode = MON_RANDOM_BST; }
    PARAMETRIZE { mode = MON_EVOLUTION; }

    u32 permittedCount = 0, swappedCount = 0;

    SetWildRandomizer(mode, TRUE);
    memset(sOriginalFor, 0, sizeof(sOriginalFor));
    for (enum Species species = 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        if (!IsSpeciesPermitted(species))
            continue;
        enum Species result = RandomizeRoute102Land(species, 0);
        // Species that already has this replacement
        EXPECT_EQ(sOriginalFor[result], SPECIES_NONE);
        sOriginalFor[result] = species;
        permittedCount++;
        if (result != species)
            swappedCount++;
    }
    // Only a few species should stay in place
    EXPECT_GT(swappedCount * 10, permittedCount * 9);
}

TEST("(Randomizer) Similar BST 1-to-1 swaps stay within 10% of the original's BST")
{
    SetWildRandomizer(MON_RANDOM_BST, TRUE);
    for (enum Species species = 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        if (!IsSpeciesPermitted(species))
            continue;
        enum Species result = RandomizeRoute102Land(species, 0);
        // Picked forms are compared by the species they were picked for
        if (!IsSpeciesPermitted(result))
            result = GET_BASE_SPECIES_ID(result);
        u32 originalBst = GetOriginalBaseStatTotal(species);
        u32 resultBst = GetOriginalBaseStatTotal(result);
        EXPECT_LT(max(originalBst, resultBst) * 10, min(originalBst, resultBst) * 11);
    }
}

#endif // RANDOMIZER_AVAILABLE
