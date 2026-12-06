#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "randomizer.h"
#include "test/test.h"

#if RANDOMIZER_AVAILABLE == TRUE

static void SetBaseStatRandomizer(enum RandomizerBaseStatMode mode)
{
    FlagSet(RANDOMIZER_FLAG_BASE_STATS);
    VarSet(RANDOMIZER_VAR_BASE_STAT_MODE, mode);
    VarSet(RANDOMIZER_VAR_BASE_STAT_SPREAD, BASE_STAT_SPREAD_NATURAL);
    PreloadRandomizationTables();
}

static bool32 IsStatDifferentForm(enum Species species)
{
    enum Species baseSpecies = GET_BASE_SPECIES_ID(species);
    return baseSpecies != species && IsSpeciesEnabled(baseSpecies) && !HasSameOriginalBaseStats(species, baseSpecies);
}

static bool32 IsVanilla(enum Species species)
{
    for (u32 stat = 0; stat < NUM_STATS; stat++)
    {
        if (GetSpeciesBaseStat(species, stat) != GetOriginalBaseStat(species, stat))
            return FALSE;
    }
    return TRUE;
}

// Each stat's share of the total in thousandths
// Returns FALSE if a stat was clamped or the total is too small
static bool32 GetSpreadShares(enum Species species, u32 *shares)
{
    u32 floors[NUM_STATS], caps[NUM_STATS], total = GetOriginalBaseStatTotal(species);

    if (total < 300)
        return FALSE;
    GetRandomizerBaseStatLimits(total, floors, caps);
    for (u32 stat = 0; stat < NUM_STATS; stat++)
    {
        if (GetSpeciesBaseStat(species, stat) <= floors[stat] || GetSpeciesBaseStat(species, stat) >= caps[stat])
            return FALSE;
        shares[stat] = GetSpeciesBaseStat(species, stat) * 1000 / total;
    }
    return TRUE;
}

static u32 GetLargestShareDifference(enum Species a, enum Species b, bool32 *comparable)
{
    u32 sharesA[NUM_STATS], sharesB[NUM_STATS], largest = 0;

    *comparable = GetSpreadShares(a, sharesA) && GetSpreadShares(b, sharesB);
    if (!*comparable)
        return 0;
    for (u32 stat = 0; stat < NUM_STATS; stat++)
    {
        u32 difference = sharesA[stat] > sharesB[stat] ? sharesA[stat] - sharesB[stat] : sharesB[stat] - sharesA[stat];
        largest = max(largest, difference);
    }
    return largest;
}

TEST("(Randomizer) Base stats are vanilla while base stat randomization is off")
{
    for (u32 species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        if (IsSpeciesEnabled(species))
            EXPECT(IsVanilla(species));
    }
}

TEST("(Randomizer) Randomized base stats keep the total and stay within their limits")
{
    enum RandomizerBaseStatMode mode;
    u32 changed = 0;
    PARAMETRIZE { mode = BASE_STATS_PER_FAMILY; }
    PARAMETRIZE { mode = BASE_STATS_PER_SPECIES; }

    SetBaseStatRandomizer(mode);
    for (u32 species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        u32 floors[NUM_STATS], caps[NUM_STATS];

        if (!IsSpeciesEnabled(species) || IsVanilla(species))
            continue;
        changed++;
        EXPECT_EQ(GetSpeciesBaseStatTotal(species), GetOriginalBaseStatTotal(species));
        GetRandomizerBaseStatLimits(GetOriginalBaseStatTotal(species), floors, caps);
        for (u32 stat = 0; stat < NUM_STATS; stat++)
        {
            EXPECT_GE(GetSpeciesBaseStat(species, stat), floors[stat]);
            EXPECT_LE(GetSpeciesBaseStat(species, stat), caps[stat]);
        }
    }
    EXPECT_GT(changed, 500);
}

TEST("(Randomizer) Forms with the same stats as their base copy the base's spread")
{
    enum RandomizerBaseStatMode mode;
    PARAMETRIZE { mode = BASE_STATS_PER_FAMILY; }
    PARAMETRIZE { mode = BASE_STATS_PER_SPECIES; }

    SetBaseStatRandomizer(mode);
    for (u32 species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        if (!IsSpeciesEnabled(species))
            continue;
        enum Species baseSpecies = GET_BASE_SPECIES_ID(species);
        if (baseSpecies == species || !IsSpeciesEnabled(baseSpecies) || IsStatDifferentForm(species))
            continue;
        for (u32 stat = 0; stat < NUM_STATS; stat++)
            EXPECT_EQ(GetSpeciesBaseStat(species, stat), GetSpeciesBaseStat(baseSpecies, stat));
    }
}

TEST("(Randomizer) Per-family base stats give an evolution line the same spread shape")
{
    u32 compared = 0;

    SetBaseStatRandomizer(BASE_STATS_PER_FAMILY);
    for (u32 species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        const struct Evolution *evolutions;

        if (!IsSpeciesEnabled(species))
            continue;
        evolutions = GetSpeciesEvolutions(species);
        for (u32 i = 0; evolutions != NULL && evolutions[i].method != EVOLUTIONS_END; i++)
        {
            enum Species target = evolutions[i].targetSpecies;
            bool32 comparable;
            u32 difference;

            if (target >= RANDOMIZER_SPECIES_COUNT || !IsSpeciesEnabled(target))
                continue;
            // Forms with their own stats can follow the main line (e.g., Own Tempo Rockruff, test config only)
            if (IsStatDifferentForm(species))
                continue;
            difference = GetLargestShareDifference(species, target, &comparable);
            if (!comparable)
                continue;
            compared++;
            EXPECT_LE(difference, 40);
        }
    }
    EXPECT_GT(compared, 50);
}

TEST("(Randomizer) Per-species base stats don't follow evolutions")
{
    u32 differs = 0;

    SetBaseStatRandomizer(BASE_STATS_PER_SPECIES);
    for (u32 species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        const struct Evolution *evolutions;

        if (!IsSpeciesEnabled(species))
            continue;
        evolutions = GetSpeciesEvolutions(species);
        for (u32 i = 0; evolutions != NULL && evolutions[i].method != EVOLUTIONS_END; i++)
        {
            enum Species target = evolutions[i].targetSpecies;
            bool32 comparable;

            if (target < RANDOMIZER_SPECIES_COUNT && IsSpeciesEnabled(target)
             && GetLargestShareDifference(species, target, &comparable) > 100 && comparable)
                differs++;
        }
    }
    EXPECT_GT(differs, 0);
}

TEST("(Randomizer) Randomized base stats are the same after the tables are rebuilt")
{
    u32 firstBuild[NUM_STATS];

    SetBaseStatRandomizer(BASE_STATS_PER_FAMILY);
    for (u32 stat = 0; stat < NUM_STATS; stat++)
        firstBuild[stat] = GetSpeciesBaseStat(SPECIES_CHARIZARD, stat);
    PreloadRandomizationTables();
    for (u32 stat = 0; stat < NUM_STATS; stat++)
        EXPECT_EQ(GetSpeciesBaseStat(SPECIES_CHARIZARD, stat), firstBuild[stat]);
}

TEST("(Randomizer) Each weighted stat spread preset is spikier than the one before")
{
    u32 previousGaps = 0;

    SetBaseStatRandomizer(BASE_STATS_PER_SPECIES);
    for (u32 spread = BASE_STAT_SPREAD_EVEN; spread < BASE_STAT_SPREAD_COUNT; spread++)
    {
        u32 gaps = 0;

        VarSet(RANDOMIZER_VAR_BASE_STAT_SPREAD, spread);
        PreloadRandomizationTables();
        // Add up the gap between each species' best and worst stat
        for (u32 species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
        {
            u32 best = 0, worst = 255;

            if (!IsSpeciesEnabled(species))
                continue;
            for (u32 stat = 0; stat < NUM_STATS; stat++)
            {
                best = max(best, GetSpeciesBaseStat(species, stat));
                worst = min(worst, GetSpeciesBaseStat(species, stat));
            }
            gaps += best - worst;
        }
        EXPECT_GT(gaps, previousGaps);
        previousGaps = gaps;
    }
}

// Where each stat's value came from, requires six different values
static bool32 GetShuffledOrder(enum Species species, u8 *order)
{
    for (u32 stat = 0; stat < NUM_STATS; stat++)
    {
        for (u32 other = stat + 1; other < NUM_STATS; other++)
        {
            if (GetOriginalBaseStat(species, stat) == GetOriginalBaseStat(species, other))
                return FALSE;
        }
    }
    for (u32 stat = 0; stat < NUM_STATS; stat++)
    {
        for (u32 from = 0; from < NUM_STATS; from++)
        {
            if (GetSpeciesBaseStat(species, stat) == GetOriginalBaseStat(species, from))
                order[stat] = from;
        }
    }
    return TRUE;
}

TEST("(Randomizer) Shuffled base stats keep each species' own values (unless none fit) and stay within their limits")
{
    enum RandomizerBaseStatMode mode;
    u32 shuffled = 0, repaired = 0;
    PARAMETRIZE { mode = BASE_STATS_PER_FAMILY; }
    PARAMETRIZE { mode = BASE_STATS_PER_SPECIES; }

    SetBaseStatRandomizer(mode);
    VarSet(RANDOMIZER_VAR_BASE_STAT_SPREAD, BASE_STAT_SPREAD_SHUFFLE);
    PreloadRandomizationTables();
    for (u32 species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        u32 floors[NUM_STATS], caps[NUM_STATS];
        u32 vanillaSum = 0, vanillaSquares = 0, sum = 0, squares = 0;

        if (!IsSpeciesEnabled(species) || IsVanilla(species))
            continue;
        shuffled++;
        // Same values in a different order have the same sum and sum of squares
        for (u32 stat = 0; stat < NUM_STATS; stat++)
        {
            u32 vanilla = GetOriginalBaseStat(species, stat), randomized = GetSpeciesBaseStat(species, stat);
            vanillaSum += vanilla;
            vanillaSquares += vanilla * vanilla;
            sum += randomized;
            squares += randomized * randomized;
        }
        EXPECT_EQ(sum, vanillaSum);
        // Species with no legal ordering get shifted to fit their limits
        if (squares != vanillaSquares)
            repaired++;
        GetRandomizerBaseStatLimits(vanillaSum, floors, caps);
        for (u32 stat = 0; stat < NUM_STATS; stat++)
        {
            EXPECT_GE(GetSpeciesBaseStat(species, stat), floors[stat]);
            EXPECT_LE(GetSpeciesBaseStat(species, stat), caps[stat]);
        }
    }
    EXPECT_GT(shuffled, 300);
    EXPECT_LT(repaired, 10);
}

TEST("(Randomizer) Per-family shuffles usually give an evolution line the same order")
{
    u32 same = 0, compared = 0;

    SetBaseStatRandomizer(BASE_STATS_PER_FAMILY);
    VarSet(RANDOMIZER_VAR_BASE_STAT_SPREAD, BASE_STAT_SPREAD_SHUFFLE);
    PreloadRandomizationTables();
    for (u32 species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        const struct Evolution *evolutions;
        u8 order[NUM_STATS], targetOrder[NUM_STATS];

        if (!IsSpeciesEnabled(species) || IsVanilla(species) || !GetShuffledOrder(species, order))
            continue;
        evolutions = GetSpeciesEvolutions(species);
        for (u32 i = 0; evolutions != NULL && evolutions[i].method != EVOLUTIONS_END; i++)
        {
            enum Species target = evolutions[i].targetSpecies;
            bool32 matches = TRUE;

            if (target >= RANDOMIZER_SPECIES_COUNT || !IsSpeciesEnabled(target) || IsVanilla(target)
             || IsStatDifferentForm(species) || !GetShuffledOrder(target, targetOrder))
                continue;
            for (u32 stat = 0; stat < NUM_STATS; stat++)
                matches &= (order[stat] == targetOrder[stat]);
            compared++;
            same += matches;
        }
    }
    Test_MgbaPrintf("SHUFFLE family same=%d compared=%d", same, compared);
    EXPECT_GT(same * 2, compared);
}

TEST("(Randomizer) Species whose values fit no ordering are shuffled as closely as their limits allow")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_KLINK; }    // 102 Defense fits no cap at its BST
    PARAMETRIZE { species = SPECIES_MORELULL; } // Three values under 20, but only HP and Speed go that low

    SetBaseStatRandomizer(BASE_STATS_PER_SPECIES);
    VarSet(RANDOMIZER_VAR_BASE_STAT_SPREAD, BASE_STAT_SPREAD_SHUFFLE);
    PreloadRandomizationTables();

    u32 floors[NUM_STATS], caps[NUM_STATS], vanilla[NUM_STATS], shuffled[NUM_STATS], moved = 0;
    GetRandomizerBaseStatLimits(GetOriginalBaseStatTotal(species), floors, caps);
    for (u32 stat = 0; stat < NUM_STATS; stat++)
    {
        vanilla[stat] = GetOriginalBaseStat(species, stat);
        shuffled[stat] = GetSpeciesBaseStat(species, stat);
        EXPECT_GE(shuffled[stat], floors[stat]);
        EXPECT_LE(shuffled[stat], caps[stat]);
    }
    EXPECT(!IsVanilla(species));
    EXPECT_EQ(GetSpeciesBaseStatTotal(species), GetOriginalBaseStatTotal(species));

    // Sorted shuffled values should be within a few points of the originals
    for (u32 i = 0; i < NUM_STATS; i++)
    {
        for (u32 j = i + 1; j < NUM_STATS; j++)
        {
            u32 temp;
            if (vanilla[j] < vanilla[i])
                SWAP(vanilla[i], vanilla[j], temp);
            if (shuffled[j] < shuffled[i])
                SWAP(shuffled[i], shuffled[j], temp);
        }
    }
    for (u32 i = 0; i < NUM_STATS; i++)
        moved += vanilla[i] > shuffled[i] ? vanilla[i] - shuffled[i] : shuffled[i] - vanilla[i];
    EXPECT_LE(moved, 12);
}

TEST("(Randomizer) Eternamax Eternatus keeps its vanilla base stats")
{
    enum RandomizerBaseStatMode mode = BASE_STATS_PER_FAMILY;
    u32 spread = 0;
    for (u32 j = 0; j < BASE_STAT_SPREAD_COUNT; j++)
    {
        PARAMETRIZE { mode = BASE_STATS_PER_FAMILY; spread = j; }
        PARAMETRIZE { mode = BASE_STATS_PER_SPECIES; spread = j; }
    }

    ASSUME(IsSpeciesEnabled(SPECIES_ETERNATUS_ETERNAMAX));
    SetBaseStatRandomizer(mode);
    VarSet(RANDOMIZER_VAR_BASE_STAT_SPREAD, spread);
    PreloadRandomizationTables();
    EXPECT(IsVanilla(SPECIES_ETERNATUS_ETERNAMAX));
}

TEST("(Randomizer) Exp yield goes up or down with randomized base HP")
{
    u32 checked = 0;

    SetBaseStatRandomizer(BASE_STATS_PER_SPECIES);
    for (u32 species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        u32 randomizedYield, vanillaYield;
        s32 hpChange;

        if (!IsSpeciesEnabled(species))
            continue;
        // A 1-point change can round away
        hpChange = (s32)GetSpeciesBaseHP(species) - (s32)GetOriginalBaseStat(species, STAT_HP);
        if (abs(hpChange) < 2)
            continue;
        randomizedYield = GetSpeciesExpYield(species);
        FlagClear(RANDOMIZER_FLAG_BASE_STATS);
        vanillaYield = GetSpeciesExpYield(species);
        FlagSet(RANDOMIZER_FLAG_BASE_STATS);
        if (hpChange > 0)
            EXPECT_GT(randomizedYield, vanillaYield);
        else
            EXPECT_LT(randomizedYield, vanillaYield);
        checked++;
    }
    EXPECT_GT(checked, 500);
}

#endif // RANDOMIZER_AVAILABLE
