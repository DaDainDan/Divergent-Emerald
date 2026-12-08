#include "global.h"
#include "event_data.h"
#include "move.h"
#include "pokemon.h"
#include "randomizer.h"
#include "test/test.h"

#if RANDOMIZER_AVAILABLE == TRUE

static void SetLearnsetRandomizer(enum RandomizerLearnsetMode mode, bool32 bias)
{
    FlagSet(RANDOMIZER_FLAG_LEARNSET);
    VarSet(RANDOMIZER_VAR_LEARNSET_MODE, mode);
    if (bias)
        FlagSet(RANDOMIZER_FLAG_LEARNSET_BIAS);
    else
        FlagClear(RANDOMIZER_FLAG_LEARNSET_BIAS);
    PreloadRandomizationTables();
}

static void SetBaseStatRandomizer(void)
{
    FlagSet(RANDOMIZER_FLAG_BASE_STATS);
    VarSet(RANDOMIZER_VAR_BASE_STAT_MODE, BASE_STATS_PER_SPECIES);
    VarSet(RANDOMIZER_VAR_BASE_STAT_SPREAD, BASE_STAT_SPREAD_NATURAL);
    PreloadRandomizationTables();
}

static bool32 HasRandomizedBaseStats(enum Species species)
{
    for (u32 stat = 0; stat < NUM_STATS; stat++)
    {
        if (GetSpeciesBaseStat(species, stat) != GetOriginalBaseStat(species, stat))
            return TRUE;
    }
    return FALSE;
}

static u32 CountRandomizedMovesOfType(enum Species species, enum Type type)
{
    u32 count = 0;

    for (u32 move = MOVE_NONE + 1; move < MOVES_COUNT; move++)
    {
        if (GetMoveType(RandomizeMove(species, move, 30)) == type)
            count++;
    }
    return count;
}

TEST("(Randomizer) Learn time mode keeps a move's category and learnTime")
{
    enum Species species;
    bool32 bias;
    PARAMETRIZE { species = SPECIES_BULBASAUR; bias = FALSE; }
    PARAMETRIZE { species = SPECIES_PIKACHU;   bias = FALSE; }
    PARAMETRIZE { species = SPECIES_RAYQUAZA;  bias = FALSE; }
    // With vanilla base stats, the bias only weights moves by type
    PARAMETRIZE { species = SPECIES_BULBASAUR; bias = TRUE; }
    PARAMETRIZE { species = SPECIES_PIKACHU;   bias = TRUE; }
    PARAMETRIZE { species = SPECIES_RAYQUAZA;  bias = TRUE; }

    SetLearnsetRandomizer(LEARNSET_LEARN_TIME, bias);
    for (u32 move = MOVE_NONE + 1; move < MOVES_COUNT; move++)
    {
        if (GetMoveCategory(move) == DAMAGE_CATEGORY_NONE)
            continue;
        if (move == MOVE_PRISM_BREAK)
            continue;

        enum LearnTime learnTime = GetMoveLearnTime(move);
        enum Move result = RandomizeMove(species, move, 10);

        EXPECT_EQ(GetMoveCategory(result), GetMoveCategory(move));
        if (learnTime == LEARN_NEVER)
            EXPECT(GetMoveLearnTime(result) >= LEARN_VERY_EARLY && GetMoveLearnTime(result) <= LEARN_UNIVERSAL);
        else
            EXPECT_EQ(GetMoveLearnTime(result), learnTime);
    }
}

TEST("(Randomizer) Learn time mode gives the same result for the same species, move and level")
{
    SetLearnsetRandomizer(LEARNSET_LEARN_TIME, FALSE);
    for (u32 move = MOVE_NONE + 1; move < MOVES_COUNT; move++)
        EXPECT_EQ(RandomizeMove(SPECIES_MEWTWO, move, 25), RandomizeMove(SPECIES_MEWTWO, move, 25));
}

TEST("(Randomizer) Learn time mode actually changes moves")
{
    u32 changed = 0;

    SetLearnsetRandomizer(LEARNSET_LEARN_TIME, FALSE);
    for (u32 move = MOVE_NONE + 1; move < MOVES_COUNT; move++)
    {
        if (RandomizeMove(SPECIES_EEVEE, move, 30) != move)
            changed++;
    }
    EXPECT_GT(changed, MOVES_COUNT / 2);
}

TEST("(Randomizer) Random learnset mode still picks from the whole move list")
{
    u32 changedLearnTime = 0;

    SetLearnsetRandomizer(LEARNSET_RANDOM, FALSE);
    for (u32 move = MOVE_NONE + 1; move < MOVES_COUNT; move++)
    {
        if (GetMoveLearnTime(RandomizeMove(SPECIES_EEVEE, move, 30)) != GetMoveLearnTime(move))
            changedLearnTime++;
    }
    EXPECT_GT(changedLearnTime, 0);
}

TEST("(Randomizer) Random learnset mode never gives out LEARN_NEVER moves")
{
    bool32 bias;
    PARAMETRIZE { bias = FALSE; }
    PARAMETRIZE { bias = TRUE; }

    SetLearnsetRandomizer(LEARNSET_RANDOM, bias);
    for (u32 move = MOVE_NONE + 1; move < MOVES_COUNT; move++)
    {
        if (move != MOVE_PRISM_BREAK)
            EXPECT_NE(GetMoveLearnTime(RandomizeMove(SPECIES_EEVEE, move, 30)), LEARN_NEVER);
    }
}

TEST("(Randomizer) Prism Break is never randomized away")
{
    enum RandomizerLearnsetMode mode;
    bool32 bias;
    PARAMETRIZE { mode = LEARNSET_RANDOM;     bias = FALSE; }
    PARAMETRIZE { mode = LEARNSET_LEARN_TIME; bias = FALSE; }
    PARAMETRIZE { mode = LEARNSET_RANDOM;     bias = TRUE; }
    PARAMETRIZE { mode = LEARNSET_LEARN_TIME; bias = TRUE; }

    SetLearnsetRandomizer(mode, bias);
    EXPECT_EQ(RandomizeMove(SPECIES_NECROZMA, MOVE_PRISM_BREAK, 100), MOVE_PRISM_BREAK);
}

TEST("(Randomizer) Move bias favors moves the Pokémon gets STAB or partial STAB from")
{
    enum Species species;
    enum Type type;
    enum RandomizerLearnsetMode mode;
    u32 unbiased, biased;
    PARAMETRIZE { species = SPECIES_CHARMANDER; type = TYPE_FIRE;   mode = LEARNSET_RANDOM; }     // Flame: there are no Flame moves
    PARAMETRIZE { species = SPECIES_SANDSHREW;  type = TYPE_GROUND; mode = LEARNSET_RANDOM; }     // Terra: STAB from all Ground-family types
    PARAMETRIZE { species = SPECIES_PIDGEY;     type = TYPE_WIND;   mode = LEARNSET_RANDOM; }     // Flying: STAB from Wind
    PARAMETRIZE { species = SPECIES_POLIWAG;    type = TYPE_ICE;    mode = LEARNSET_RANDOM; }     // Water: partial STAB from Ice
    PARAMETRIZE { species = SPECIES_SHUPPET;    type = TYPE_DARK;   mode = LEARNSET_RANDOM; }     // Ghost: partial STAB from Dark
    PARAMETRIZE { species = SPECIES_CHARMANDER; type = TYPE_FIRE;   mode = LEARNSET_LEARN_TIME; }
    PARAMETRIZE { species = SPECIES_SANDSHREW;  type = TYPE_GROUND; mode = LEARNSET_LEARN_TIME; }
    PARAMETRIZE { species = SPECIES_PIDGEY;     type = TYPE_WIND;   mode = LEARNSET_LEARN_TIME; }
    PARAMETRIZE { species = SPECIES_POLIWAG;    type = TYPE_ICE;    mode = LEARNSET_LEARN_TIME; }
    PARAMETRIZE { species = SPECIES_SHUPPET;    type = TYPE_DARK;   mode = LEARNSET_LEARN_TIME; }

    ASSUME(GetSpeciesType(SPECIES_CHARMANDER, 0) == TYPE_FLAME);
    ASSUME(GetSpeciesType(SPECIES_SANDSHREW, 0) == TYPE_TERRA);
    ASSUME(GetSpeciesType(SPECIES_PIDGEY, 0) == TYPE_FLYING);
    ASSUME(GetSpeciesType(SPECIES_POLIWAG, 0) == TYPE_WATER && GetSpeciesType(SPECIES_POLIWAG, 1) == TYPE_WATER);
    ASSUME(GetSpeciesType(SPECIES_SHUPPET, 0) == TYPE_GHOST && GetSpeciesType(SPECIES_SHUPPET, 1) == TYPE_GHOST);

    SetLearnsetRandomizer(mode, FALSE);
    unbiased = CountRandomizedMovesOfType(species, type);
    SetLearnsetRandomizer(mode, TRUE);
    biased = CountRandomizedMovesOfType(species, type);
    EXPECT_GT(biased, unbiased + unbiased / 2);
}

TEST("(Randomizer) Move bias with randomized base stats favors the category the stats suit")
{
    u32 checked = 0;

    SetLearnsetRandomizer(LEARNSET_RANDOM, TRUE);
    SetBaseStatRandomizer();
    for (u32 species = SPECIES_BULBASAUR; species <= SPECIES_ARCANINE; species++)
    {
        u32 counts[DAMAGE_CATEGORY_STATUS + 1] = {0};
        u32 attack, spAttack, average = 0;

        if (!IsSpeciesEnabled(species) || !HasRandomizedBaseStats(species))
            continue;
        for (u32 stat = 0; stat < NUM_STATS; stat++)
            average += GetSpeciesBaseStat(species, stat);
        average /= NUM_STATS;
        attack = GetSpeciesBaseAttack(species);
        spAttack = GetSpeciesBaseSpAttack(species);
        for (u32 move = MOVE_NONE + 1; move < MOVES_COUNT; move++)
            counts[GetMoveCategory(RandomizeMove(species, move, 30))]++;

        if (attack * 2 >= spAttack * 3)
        {
            EXPECT_GT(counts[DAMAGE_CATEGORY_PHYSICAL], counts[DAMAGE_CATEGORY_SPECIAL]);
            checked++;
        }
        else if (spAttack * 2 >= attack * 3)
        {
            EXPECT_GT(counts[DAMAGE_CATEGORY_SPECIAL], counts[DAMAGE_CATEGORY_PHYSICAL]);
            checked++;
        }
        if (attack * 4 <= average * 3 && spAttack * 4 <= average * 3)
        {
            EXPECT_GT(counts[DAMAGE_CATEGORY_STATUS], counts[DAMAGE_CATEGORY_PHYSICAL]);
            EXPECT_GT(counts[DAMAGE_CATEGORY_STATUS], counts[DAMAGE_CATEGORY_SPECIAL]);
            checked++;
        }
    }
    EXPECT_GT(checked, 0);
}

TEST("(Randomizer) Move bias with randomized base stats keeps learn time mode's learnTime but not its category")
{
    u32 changedCategory = 0;

    SetLearnsetRandomizer(LEARNSET_LEARN_TIME, TRUE);
    SetBaseStatRandomizer();
    ASSUME(HasRandomizedBaseStats(SPECIES_EEVEE));
    for (u32 move = MOVE_NONE + 1; move < MOVES_COUNT; move++)
    {
        if (move == MOVE_PRISM_BREAK)
            continue;

        enum LearnTime learnTime = GetMoveLearnTime(move);
        enum Move result = RandomizeMove(SPECIES_EEVEE, move, 30);

        if (learnTime == LEARN_NEVER)
            EXPECT(GetMoveLearnTime(result) >= LEARN_VERY_EARLY && GetMoveLearnTime(result) <= LEARN_UNIVERSAL);
        else
            EXPECT_EQ(GetMoveLearnTime(result), learnTime);
        if (GetMoveCategory(result) != GetMoveCategory(move))
            changedCategory++;
    }
    EXPECT_GT(changedCategory, 0);
}

TEST("(Randomizer) Move bias keeps learn time mode's categories for a Pokémon whose base stats stay vanilla")
{
    ASSUME(IsSpeciesEnabled(SPECIES_ETERNATUS_ETERNAMAX));

    SetLearnsetRandomizer(LEARNSET_LEARN_TIME, TRUE);
    SetBaseStatRandomizer();
    ASSUME(!HasRandomizedBaseStats(SPECIES_ETERNATUS_ETERNAMAX));
    for (u32 move = MOVE_NONE + 1; move < MOVES_COUNT; move++)
    {
        if (move != MOVE_PRISM_BREAK)
            EXPECT_EQ(GetMoveCategory(RandomizeMove(SPECIES_ETERNATUS_ETERNAMAX, move, 30)), GetMoveCategory(move));
    }
}

TEST("(Randomizer) Move bias gives the same result for the same species, move and level")
{
    enum RandomizerLearnsetMode mode;
    PARAMETRIZE { mode = LEARNSET_RANDOM; }
    PARAMETRIZE { mode = LEARNSET_LEARN_TIME; }

    SetLearnsetRandomizer(mode, TRUE);
    FlagSet(RANDOMIZER_FLAG_TYPES);
    SetBaseStatRandomizer();
    for (u32 move = MOVE_NONE + 1; move < MOVES_COUNT; move++)
        EXPECT_EQ(RandomizeMove(SPECIES_MEWTWO, move, 25), RandomizeMove(SPECIES_MEWTWO, move, 25));
}

#endif // RANDOMIZER_AVAILABLE
