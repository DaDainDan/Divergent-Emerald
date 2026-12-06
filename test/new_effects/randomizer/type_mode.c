#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "randomizer.h"
#include "test/test.h"

#if RANDOMIZER_AVAILABLE == TRUE

static void SetTypeRandomizer(enum RandomizerTypeMode mode)
{
    FlagSet(RANDOMIZER_FLAG_TYPES);
    VarSet(RANDOMIZER_VAR_TYPE_MODE, mode);
    PreloadRandomizationTables();
}

static bool32 IsRollableType(enum Type type)
{
    return type != TYPE_NONE && type != TYPE_MYSTERY && type != TYPE_STELLAR;
}

static bool32 IsRandomizable(enum Species species)
{
    return IsSpeciesEnabled(species)
        && !IsTypeRandomizerBanned(species)
        && IsRollableType(gSpeciesInfo[species].types[0])
        && IsRollableType(gSpeciesInfo[species].types[1]);
}

// Wherever two species had the same vanilla type, they must have the same randomized type
static bool32 ShareTypeSwap(enum Species a, enum Species b)
{
    for (u32 i = 0; i < 2; i++)
    {
        for (u32 j = 0; j < 2; j++)
        {
            if (gSpeciesInfo[a].types[i] == gSpeciesInfo[b].types[j]
             && GetSpeciesType(a, i) != GetSpeciesType(b, j))
                return FALSE;
        }
    }
    return TRUE;
}

TEST("(Randomizer) Types are vanilla while type randomization is off")
{
    for (u32 species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        if (!IsSpeciesEnabled(species))
            continue;
        EXPECT_EQ(GetSpeciesType(species, 0), gSpeciesInfo[species].types[0]);
        EXPECT_EQ(GetSpeciesType(species, 1), gSpeciesInfo[species].types[1]);
    }
}

TEST("(Randomizer) Randomized types keep mono/dual and never pair related types")
{
    enum RandomizerTypeMode mode;
    PARAMETRIZE { mode = TYPES_PER_FAMILY; }
    PARAMETRIZE { mode = TYPES_PER_SPECIES; }

    SetTypeRandomizer(mode);
    for (u32 species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        if (!IsRandomizable(species))
            continue;

        enum Type type1 = GetSpeciesType(species, 0);
        enum Type type2 = GetSpeciesType(species, 1);
        EXPECT(IsRollableType(type1));
        EXPECT(IsRollableType(type2));
        if (gSpeciesInfo[species].types[0] == gSpeciesInfo[species].types[1])
            EXPECT_EQ(type1, type2);
        else
            EXPECT_NE(GetRandomizerTypeGroup(type1), GetRandomizerTypeGroup(type2));
    }
}

TEST("(Randomizer) Castform, Arceus and Silvally keep their vanilla types")
{
    enum RandomizerTypeMode mode;
    PARAMETRIZE { mode = TYPES_PER_FAMILY; }
    PARAMETRIZE { mode = TYPES_PER_SPECIES; }

    SetTypeRandomizer(mode);
    for (u32 species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        if (!IsSpeciesEnabled(species) || !IsTypeRandomizerBanned(species))
            continue;
        EXPECT_EQ(GetSpeciesType(species, 0), gSpeciesInfo[species].types[0]);
        EXPECT_EQ(GetSpeciesType(species, 1), gSpeciesInfo[species].types[1]);
    }
}

TEST("(Randomizer) Forms share their species' type swap")
{
    enum RandomizerTypeMode mode;
    PARAMETRIZE { mode = TYPES_PER_FAMILY; }
    PARAMETRIZE { mode = TYPES_PER_SPECIES; }

    SetTypeRandomizer(mode);
    for (u32 species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        if (!IsRandomizable(species))
            continue;
        enum Species baseSpecies = GET_BASE_SPECIES_ID(species);
        if (species == baseSpecies || !IsRandomizable(baseSpecies))
            continue;
        EXPECT(ShareTypeSwap(baseSpecies, species));
    }
}

TEST("(Randomizer) Per-family types follow evolutions")
{
    SetTypeRandomizer(TYPES_PER_FAMILY);
    for (u32 species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        if (!IsRandomizable(species))
            continue;
        const struct Evolution *evolutions = GetSpeciesEvolutions(species);
        if (evolutions == NULL)
            continue;
        for (u32 i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
        {
            enum Species target = evolutions[i].targetSpecies;
            if (target < RANDOMIZER_SPECIES_COUNT && IsRandomizable(target))
                EXPECT(ShareTypeSwap(species, target));
        }
    }
}

TEST("(Randomizer) Per-species types don't follow evolutions")
{
    u32 differs = 0;

    SetTypeRandomizer(TYPES_PER_SPECIES);
    for (u32 species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        if (!IsRandomizable(species))
            continue;
        const struct Evolution *evolutions = GetSpeciesEvolutions(species);
        if (evolutions == NULL)
            continue;
        for (u32 i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
        {
            enum Species target = evolutions[i].targetSpecies;
            if (target < RANDOMIZER_SPECIES_COUNT && IsRandomizable(target) && !ShareTypeSwap(species, target))
                differs++;
        }
    }
    EXPECT_GT(differs, 0);
}

TEST("(Randomizer) Randomized types are the same every time the table is built")
{
    enum Type firstBuild[2];

    SetTypeRandomizer(TYPES_PER_FAMILY);
    firstBuild[0] = GetSpeciesType(SPECIES_CHARIZARD, 0);
    firstBuild[1] = GetSpeciesType(SPECIES_CHARIZARD, 1);
    PreloadRandomizationTables();
    EXPECT_EQ(GetSpeciesType(SPECIES_CHARIZARD, 0), firstBuild[0]);
    EXPECT_EQ(GetSpeciesType(SPECIES_CHARIZARD, 1), firstBuild[1]);
}

#endif // RANDOMIZER_AVAILABLE
