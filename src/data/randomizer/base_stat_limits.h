#include "constants/pokemon.h"
#include "constants/species.h"

// Floors and caps for randomized base stats. A species with a base stat total at or below
// BASE_STAT_LIMITS_LOW_BST uses the low limits, at or above BASE_STAT_LIMITS_HIGH_BST the high
// limits, and in between they slide linearly from one to the other.
#define BASE_STAT_LIMITS_LOW_BST    325
#define BASE_STAT_LIMITS_HIGH_BST   550

// These species keep their vanilla base stats in every mode
static const enum Species sBaseStatRandomizerExcludedSpecies[] =
{
    SPECIES_ETERNATUS_ETERNAMAX,
};

struct BaseStatLimit
{
    u8 floor;
    u8 cap;
};

static const struct BaseStatLimit sBaseStatLimitsLow[NUM_STATS] =
{
    [STAT_HP]    = {10,  85},
    [STAT_ATK]   = {20, 100},
    [STAT_DEF]   = {30, 100},
    [STAT_SPEED] = { 5,  85},
    [STAT_SPATK] = {20, 100},
    [STAT_SPDEF] = {30, 100},
};

static const struct BaseStatLimit sBaseStatLimitsHigh[NUM_STATS] =
{
    [STAT_HP]    = {50, 200},
    [STAT_ATK]   = {50, 200},
    [STAT_DEF]   = {60, 200},
    [STAT_SPEED] = { 5, 150},
    [STAT_SPATK] = {50, 200},
    [STAT_SPDEF] = {60, 200},
};

// Each stat's share of the total is weighted by a random roll from weightMin to weightMax, squared
// for the spikier presets. Each preset was tuned to a median unevenness (the standard deviation of
// a Pokémon's six stats over their average) across every species. NATURAL matches the game's own
// base stats, which sit at 0.21.
struct BaseStatSpreadPreset
{
    u8 weightMin;
    u8 weightMax;
    bool8 squared;
};

// BASE_STAT_SPREAD_SHUFFLE doesn't use weights, so it isn't listed
static const struct BaseStatSpreadPreset sBaseStatSpreadPresets[BASE_STAT_SPREAD_COUNT] =
{
    [BASE_STAT_SPREAD_EVEN]    = {12, 16, FALSE}, // 0.10
    [BASE_STAT_SPREAD_NATURAL] = { 8, 16, FALSE}, // 0.20
    [BASE_STAT_SPREAD_VARIED]  = { 5, 16, FALSE}, // 0.30
    [BASE_STAT_SPREAD_SPIKY]   = { 7, 16, TRUE},  // 0.39
    [BASE_STAT_SPREAD_EXTREME] = { 3, 16, TRUE},  // 0.51
};
