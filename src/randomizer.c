#include "randomizer.h"
#include "pokemon.h"

u32 GetOriginalBaseStat(enum Species species, enum Stat stat)
{
    const struct SpeciesInfo *info = &gSpeciesInfo[species];
    switch (stat)
    {
    case STAT_HP:
        return info->baseHP;
    case STAT_ATK:
        return info->baseAttack;
    case STAT_DEF:
        return info->baseDefense;
    case STAT_SPEED:
        return info->baseSpeed;
    case STAT_SPATK:
        return info->baseSpAttack;
    case STAT_SPDEF:
        return info->baseSpDefense;
    default:
        return 0;
    }
}

u32 GetOriginalBaseStatTotal(enum Species species)
{
    u32 total = 0;
    for (u32 stat = 0; stat < NUM_STATS; stat++)
        total += GetOriginalBaseStat(species, stat);
    return total;
}

bool32 HasSameOriginalBaseStats(enum Species a, enum Species b)
{
    for (u32 stat = 0; stat < NUM_STATS; stat++)
    {
        if (GetOriginalBaseStat(a, stat) != GetOriginalBaseStat(b, stat))
            return FALSE;
    }
    return TRUE;
}

#if RANDOMIZER_AVAILABLE != TRUE

enum Species RandomizeMon(enum RandomizerReason reason, enum RandomizerSpeciesMode mode, u32 seed, enum Species species){
    return species;
}

enum Move RandomizeMove(enum Species species, enum Move move, u16 level){
    return move;
}

enum Ability RandomizeAbility(enum Species species, enum Ability ability){
    return ability;
}

struct TrainerMon RandomizeTrainerMon(const struct Trainer* trainer, u8 monsCount, u8 slot, u16 baseSeed){
    return trainer->party[slot];
}

void PreloadRandomizationTables(){};

enum Species RandomizeStarter(u16 starterSlot, const u16* originalStarters){
    return originalStarters[starterSlot];
}

enum Species RandomizeWildEncounter(enum Species species, u8 mapNum, u8 mapGroup, enum WildPokemonArea area, u8 slot){
    return species;
}

enum Species RandomizeStaticEncounterMon(enum Species species, u8 mapNum, u8 mapGroup, u8 localId){
    return species;
}

enum Item RandomizeFoundItem(enum Item itemId, u8 mapNum, u8 mapGroup, u8 localId){
    return itemId;
}
void FindItemRandomize_NativeCall(struct ScriptContext *ctx){}
void FindHiddenItemRandomize_NativeCall(struct ScriptContext *ctx){}

void ResetRandomizerNewGameSettings(void){}
void ApplyRandomizerNewGameSettings(void){}

bool32 IsRandomizerFeatureEnabled(enum RandomizerFeature feature){
    return FALSE;
}

u32 GetRandomizerMode(enum RandomizerMode mode){
    return 0;
}

u32 GetRandomizerModeCount(enum RandomizerMode mode){
    return 0;
}

u32 GetRandomizerFeatureSetting(enum RandomizerFeature feature){
    return FALSE;
}

u32 GetRandomizerModeSetting(enum RandomizerMode mode){
    return 0;
}

enum Type RandomizeSpeciesType(enum Species species, u8 slot){
    return gSpeciesInfo[species].types[slot];
}

u32 RandomizeSpeciesBaseStat(enum Species species, enum Stat stat){
    return GetOriginalBaseStat(species, stat);
}

#else // Real definitions

#include "main.h"
#include "new_game.h"
#include "item.h"
#include "move.h"
#include "pokeball.h"
#include "event_data.h"
#include "field_control_avatar.h"
#include "pokemon.h"
#include "script.h"
#include "data.h"
#include "string_util.h"
#include "malloc.h"
#include "battle_util.h"
#include "constants/moves.h"
#include "constants/abilities.h"
#include "data/randomizer/special_form_tables.h"
#include "data/randomizer/trainers_exclusions.h"
#include "data/randomizer/moves_abilities_bans.h"
#include "data/randomizer/type_weights.h"
#include "data/randomizer/base_stat_limits.h"
#include "data/randomizer/stat_orders.h"

struct Sfc32State RandomizerRandSeed(enum RandomizerReason reason, u32 data1, u32 data2);
// Returns the next number from a randomizer seed.
u32 RandomizerNextRange(struct Sfc32State* state, u32 range);

u16 RandomizerRand(enum RandomizerReason reason, u32 data1, u32 data2);
u16 RandomizerRandRange(enum RandomizerReason reason, u32 data1, u32 data2, u16 range);
bool8 isMoveAllowed(enum Move move);

static inline u16 RandomizerNext(struct Sfc32State* state)
{
    return _SFC32_Next_Stream(state, RANDOMIZER_STREAM) >> 16;
}

u32 GetRandomizerSeed(void)
{
    u32 seed = ((u32)VarGet(RANDOMIZER_VAR_SEED_H) << 16) | VarGet(RANDOMIZER_VAR_SEED_L);

    // if no custom seed was chosen, default to trainer ID
    if (seed == 0)
        seed = GetTrainerId(gSaveBlock2Ptr->playerTrainerId);
    return seed;
}

EWRAM_DATA struct RandomizerSettings gRandomizerNewGameSettings = {0};

static const u8 sFeatureConfigs[RANDOMIZER_FEATURE_COUNT] =
{
    [RANDOMIZER_FEATURE_WILD_MON]    = RANDOMIZE_WILD_MON,
    [RANDOMIZER_FEATURE_FIELD_ITEMS] = RANDOMIZE_FIELD_ITEMS,
    [RANDOMIZER_FEATURE_TRAINER_MON] = RANDOMIZE_TRAINER_MON,
    [RANDOMIZER_FEATURE_STATIC_MON]  = RANDOMIZE_STATIC_MON,
    [RANDOMIZER_FEATURE_STARTERS]    = RANDOMIZE_STARTERS,
    [RANDOMIZER_FEATURE_LEARNSET]    = RANDOMIZE_LEARNSET,
    [RANDOMIZER_FEATURE_ABILITIES]   = RANDOMIZE_ABILITIES,
    [RANDOMIZER_FEATURE_TYPES]       = RANDOMIZE_TYPES,
    [RANDOMIZER_FEATURE_BASE_STATS]  = RANDOMIZE_BASE_STATS,
};

static const u16 sFeatureFlags[RANDOMIZER_FEATURE_COUNT] =
{
    [RANDOMIZER_FEATURE_WILD_MON]    = RANDOMIZER_FLAG_WILD_MON,
    [RANDOMIZER_FEATURE_FIELD_ITEMS] = RANDOMIZER_FLAG_FIELD_ITEMS,
    [RANDOMIZER_FEATURE_TRAINER_MON] = RANDOMIZER_FLAG_TRAINER_MON,
    [RANDOMIZER_FEATURE_STATIC_MON]  = RANDOMIZER_FLAG_STATIC_MON,
    [RANDOMIZER_FEATURE_STARTERS]    = RANDOMIZER_FLAG_STARTERS,
    [RANDOMIZER_FEATURE_LEARNSET]    = RANDOMIZER_FLAG_LEARNSET,
    [RANDOMIZER_FEATURE_ABILITIES]   = RANDOMIZER_FLAG_ABILITIES,
    [RANDOMIZER_FEATURE_TYPES]       = RANDOMIZER_FLAG_TYPES,
    [RANDOMIZER_FEATURE_BASE_STATS]  = RANDOMIZER_FLAG_BASE_STATS,
};

// On/off modes are stored in a flag, the rest in a var
struct RandomizerModeInfo
{
    u8 config;
    u8 count;
    u8 defaultValue;
    u16 var;
    u16 flag;
};

static const struct RandomizerModeInfo sModeInfo[RANDOMIZER_MODE_COUNT] =
{
    [RANDOMIZER_MODE_SPECIES] =
    {
        .config = RANDOMIZER_MON_MODE,
        .count = MON_MODE_COUNT,
        .defaultValue = MON_RANDOM,
        .var = RANDOMIZER_VAR_MON_MODE,
    },
    [RANDOMIZER_MODE_WILD_ONE_TO_ONE] =
    {
        .config = RANDOMIZER_WILD_ONE_TO_ONE,
        .count = 2,
        .defaultValue = FALSE,
        .flag = RANDOMIZER_FLAG_WILD_ONE_TO_ONE,
    },
    [RANDOMIZER_MODE_STARTER_THREE_STAGE] =
    {
        .config = RANDOMIZER_STARTER_THREE_STAGE,
        .count = 2,
        .defaultValue = FALSE,
        .flag = RANDOMIZER_FLAG_STARTER_THREE_STAGE,
    },
    [RANDOMIZER_MODE_STARTER_TIER] =
    {
        .config = RANDOMIZER_STARTER_TIER,
        .count = STARTER_TIER_COUNT,
        .defaultValue = STARTER_TIER_MATCH,
        .var = RANDOMIZER_VAR_STARTER_TIER,
    },
    [RANDOMIZER_MODE_LEARNSET] =
    {
        .config = RANDOMIZER_LEARNSET_MODE,
        .count = LEARNSET_MODE_COUNT,
        .defaultValue = LEARNSET_RANDOM,
        .var = RANDOMIZER_VAR_LEARNSET_MODE,
    },
    [RANDOMIZER_MODE_LEARNSET_BIAS] =
    {
        .config = RANDOMIZER_LEARNSET_BIAS,
        .count = 2,
        .defaultValue = TRUE,
        .flag = RANDOMIZER_FLAG_LEARNSET_BIAS,
    },
    [RANDOMIZER_MODE_FIELD_ITEMS] =
    {
        .config = RANDOMIZER_FIELD_ITEM_MODE,
        .count = FIELD_ITEM_MODE_COUNT,
        .defaultValue = FIELD_ITEMS_RANDOM,
        .var = RANDOMIZER_VAR_FIELD_ITEM_MODE,
    },
    [RANDOMIZER_MODE_TYPES] =
    {
        .config = RANDOMIZER_TYPE_MODE,
        .count = TYPE_MODE_COUNT,
        .defaultValue = TYPES_PER_SPECIES,
        .var = RANDOMIZER_VAR_TYPE_MODE,
    },
    [RANDOMIZER_MODE_BASE_STATS] =
    {
        .config = RANDOMIZER_BASE_STAT_MODE,
        .count = BASE_STAT_MODE_COUNT,
        .defaultValue = BASE_STATS_PER_SPECIES,
        .var = RANDOMIZER_VAR_BASE_STAT_MODE,
    },
    [RANDOMIZER_MODE_BASE_STAT_SPREAD] =
    {
        .config = RANDOMIZER_BASE_STAT_SPREAD,
        .count = BASE_STAT_SPREAD_COUNT,
        .defaultValue = BASE_STAT_SPREAD_NATURAL,
        .var = RANDOMIZER_VAR_BASE_STAT_SPREAD,
    },
};

void ResetRandomizerNewGameSettings(void)
{
    gRandomizerNewGameSettings.features = 0;
    for (u32 i = 0; i < RANDOMIZER_MODE_COUNT; i++)
        gRandomizerNewGameSettings.modes[i] = sModeInfo[i].defaultValue;
    gRandomizerNewGameSettings.seed = 0;
}

void ApplyRandomizerNewGameSettings(void)
{
    for (u32 i = 0; i < RANDOMIZER_FEATURE_COUNT; i++)
    {
        if (gRandomizerNewGameSettings.features & (1u << i))
            FlagSet(sFeatureFlags[i]);
    }
    for (u32 i = 0; i < RANDOMIZER_MODE_COUNT; i++)
    {
        if (sModeInfo[i].flag != 0 && gRandomizerNewGameSettings.modes[i])
            FlagSet(sModeInfo[i].flag);
        else if (sModeInfo[i].var != 0)
            VarSet(sModeInfo[i].var, gRandomizerNewGameSettings.modes[i]);
    }
    VarSet(RANDOMIZER_VAR_SEED_L, gRandomizerNewGameSettings.seed & 0xFFFF);
    VarSet(RANDOMIZER_VAR_SEED_H, gRandomizerNewGameSettings.seed >> 16);
}

bool32 IsRandomizerFeatureEnabled(enum RandomizerFeature feature)
{
    if (feature >= RANDOMIZER_FEATURE_COUNT)
        return FALSE;
    if (sFeatureConfigs[feature] == RANDOMIZER_PER_SAVE)
        return FlagGet(sFeatureFlags[feature]);
    return sFeatureConfigs[feature];
}

u32 GetRandomizerMode(enum RandomizerMode mode)
{
    const struct RandomizerModeInfo *info = &sModeInfo[mode];
    u32 value;

    if (info->config != RANDOMIZER_PER_SAVE)
        return info->config;
    if (info->flag != 0)
        return FlagGet(info->flag);

    value = VarGet(info->var);
    return value < info->count ? value : info->defaultValue;
}

u32 GetRandomizerModeCount(enum RandomizerMode mode)
{
    return sModeInfo[mode].count;
}

u32 GetRandomizerFeatureSetting(enum RandomizerFeature feature)
{
    return feature < RANDOMIZER_FEATURE_COUNT ? sFeatureConfigs[feature] : FALSE;
}

u32 GetRandomizerModeSetting(enum RandomizerMode mode)
{
    return sModeInfo[mode].config;
}

bool32 IsSpeciesPermitted(enum Species species)
{
    if (species == SPECIES_NONE)
        return FALSE;
    // Catch-all for disabled species.
    if (gSpeciesInfo[species].baseHP == 0)
        return FALSE;
    if (gSpeciesInfo[species].randomizerMode == MON_RANDOMIZER_INVALID)
        return FALSE;

    return TRUE;
};

// Forms that can't be picked are randomized as their base form (e.g., Lycanroc-Midnight)
static enum Species GetRandomizableSpecies(enum Species species)
{
    enum Species baseSpecies;

    // Skip disabled species, GET_BASE_SPECIES_ID asserts on them
    if (IsSpeciesPermitted(species) || gSpeciesInfo[species].baseHP == 0)
        return species;

    baseSpecies = GET_BASE_SPECIES_ID(species);
    return IsSpeciesPermitted(baseSpecies) ? baseSpecies : species;
}


/* Seeds an SFC32 random number generator state for the randomizer.

SFC32 can be seeded with up to 96 bits of data.
32 are used for the randomizer reason, which is mixed with the seed.
data1 and data2 are 64 bits of data that a caller can use for
any purpose they wish. Certain groups of functions will assign a purpose to
these: for example, RandomizeMon uses data2 for the original species number.
data2 is also mixed with the seed.
*/
struct Sfc32State RandomizerRandSeed(enum RandomizerReason reason, u32 data1, u32 data2)
{
    struct Sfc32State state;
    u32 i;
    const u32 randomizerSeed = GetRandomizerSeed();

    state.a = randomizerSeed + (u32)reason;
    state.b = randomizerSeed ^ data2;
    state.c = data1;
    state.ctr = RANDOMIZER_STREAM;

    for (i = 0; i < 10; i++)
    {
        _SFC32_Next_Stream(&state, RANDOMIZER_STREAM);
    }

    return state;
}


// This uses a slightly accelerated bitmasking method.
u32 RandomizerNextRange(struct Sfc32State* state, u32 range)
{
    u32 next_power_of_two, mask, result;
    if (range < 2)
        return 0;
    else if (range == UINT32_MAX)
        return _SFC32_Next_Stream(state, RANDOMIZER_STREAM);

    next_power_of_two = range;
    --next_power_of_two;
    next_power_of_two |= next_power_of_two >> 1;
    next_power_of_two |= next_power_of_two >> 2;
    next_power_of_two |= next_power_of_two >> 4;
    next_power_of_two |= next_power_of_two >> 8;
    next_power_of_two |= next_power_of_two >> 16;
    ++next_power_of_two;

    mask = next_power_of_two - 1;

    do
    {
        result = _SFC32_Next_Stream(state, RANDOMIZER_STREAM) & mask;
    } while (result >= range);

    return result;
}

// Functions for producing single seeded random numbers.
u16 RandomizerRand(enum RandomizerReason reason, u32 data1, u32 data2)
{
    struct Sfc32State state;
    state = RandomizerRandSeed(reason, data1, data2);
    return RandomizerNext(&state);
}

u16 RandomizerRandRange(enum RandomizerReason reason, u32 data1, u32 data2, u16 range)
{
    struct Sfc32State state;
    state = RandomizerRandSeed(reason, data1, data2);
    return RandomizerNextRange(&state, range);
}

// Utility functions for the field item randomizer.
static inline bool32 IsItemTMHM(enum Item itemId)
{
    return GetItemPocket(itemId) == POCKET_TM_HM;
}

static inline bool32 IsItemHM(enum Item itemId)
{
    return itemId >= ITEM_HM01 && IsItemTMHM(itemId);
}

static inline bool32 IsKeyItem(enum Item itemId)
{
    return GetItemPocket(itemId) == POCKET_KEY_ITEMS;
}

// Don't randomize HMs or key items, that can make the game unwinnable.
static inline bool32 ShouldRandomizeItem(enum Item itemId)
{
    return !(IsItemHM(itemId) || IsKeyItem(itemId) || itemId == ITEM_NONE);
}

#include "data/randomizer/item_whitelist.h"
#include "data/randomizer/item_pools.h"

enum FieldItemPool GetFieldItemPool(enum Item itemId)
{
    for (u32 i = 0; i < ARRAY_COUNT(sFieldItemPoolOverrides); i++)
    {
        if (sFieldItemPoolOverrides[i].item == itemId)
            return sFieldItemPoolOverrides[i].pool;
    }

    switch (GetItemPocket(itemId))
    {
    case POCKET_POKE_BALLS:
        return FIELD_ITEM_POOL_POKE_BALL;
    case POCKET_BERRIES:
        return FIELD_ITEM_POOL_BERRY;
    case POCKET_ITEMS:
        return sFieldItemTypePools[gItemsInfo[itemId].sortType];
    default:
        return FIELD_ITEM_POOL_NONE;
    }
}

static enum Item RandomizeFieldItemByPool(struct Sfc32State *state, enum Item itemId)
{
    enum FieldItemPool pool = GetFieldItemPool(itemId);
    u32 i, count = 0;

    if (pool == FIELD_ITEM_POOL_NONE)
        return itemId;

    for (i = 0; i < ITEM_WHITELIST_SIZE; i++)
    {
        if (GetFieldItemPool(sRandomizerItemWhitelist[i]) == pool)
            count++;
    }
    if (count == 0)
        return itemId;

    count = RandomizerNextRange(state, count);
    for (i = 0; i < ITEM_WHITELIST_SIZE; i++)
    {
        if (GetFieldItemPool(sRandomizerItemWhitelist[i]) == pool && count-- == 0)
            return sRandomizerItemWhitelist[i];
    }
    return itemId;
}

static enum Item RandomizeFieldItemFromSeed(enum Item itemId, enum RandomizerReason reason, u32 seed)
{
    if (!IsRandomizerFeatureEnabled(RANDOMIZER_FEATURE_FIELD_ITEMS))
        return itemId;

    struct Sfc32State state;
    enum Item result;

    if (!ShouldRandomizeItem(itemId))
        return itemId;

    state = RandomizerRandSeed(reason, seed, itemId);

    // TMs can only become other TMs
    if (IsItemTMHM(itemId))
        return RandomizerNextRange(&state, RANDOMIZER_MAX_TM - ITEM_TM01 + 1) + ITEM_TM01;

    if (GetRandomizerMode(RANDOMIZER_MODE_FIELD_ITEMS) == FIELD_ITEMS_GROUPED)
        return RandomizeFieldItemByPool(&state, itemId);

    do {
        result = sRandomizerItemWhitelist[RandomizerNextRange(&state, ITEM_WHITELIST_SIZE)];
    } while(!ShouldRandomizeItem(result) || IsItemTMHM(result));

    return result;
}

// Given a found item and its location in the game, returns a replacement for that item.
enum Item RandomizeFoundItem(enum Item itemId, u8 mapNum, u8 mapGroup, u8 localId)
{
    u32 mapSeed;

    // Seed based on the original item and object event.
    mapSeed = ((u32)mapGroup) << 16;
    mapSeed |= ((u32)mapNum) << 8;
    mapSeed |= localId;

    return RandomizeFieldItemFromSeed(itemId, RANDOMIZER_REASON_FIELD_ITEM, mapSeed);
}

// Takes a SpecialVar as an argument to simplify handling separate scripts.
static inline void RandomizeFoundItemScript(u16 *scriptVar)
{
    // Pull the object event information from the current object event.
    u8 objEvent = gSelectedObjectEvent;
    *scriptVar = RandomizeFoundItem(
        *scriptVar,
        gObjectEvents[objEvent].mapGroup,
        gObjectEvents[objEvent].mapNum,
        gObjectEvents[objEvent].localId);
}

// These functions are invoked by the scripts that handle found items and
// write the results of the randomization to the correct script variable.
void FindItemRandomize_NativeCall(struct ScriptContext *ctx)
{
    RandomizeFoundItemScript(&gSpecialVar_0x8000);
}

// Hidden items are seeded by their flag (VAR_0x8004)
void FindHiddenItemRandomize_NativeCall(struct ScriptContext *ctx)
{
    gSpecialVar_0x8005 = RandomizeFieldItemFromSeed(gSpecialVar_0x8005, RANDOMIZER_REASON_HIDDEN_ITEM, gSpecialVar_0x8004);
}

struct SpeciesTable
{
    // Stores the group records for each species.
    u16 groupData[RANDOMIZER_SPECIES_COUNT];
    u16 speciesToGroupIndex[RANDOMIZER_SPECIES_COUNT];
    // Maps a group data index to a species.
    enum Species groupIndexToSpecies[RANDOMIZER_SPECIES_COUNT];
};

#define GROUP_INVALID   0xFFFF

static inline u16 GetSpeciesGroup(const struct SpeciesTable* table, enum Species species)
{
    u16 groupEntry;
    groupEntry = table->groupData[table->speciesToGroupIndex[species]];

    // #ifndef NDEBUG
    //     MgbaPrintf(MGBA_LOG_INFO, "GetSpeciesGroup: input %lu species %lu group %lu",
    //         (unsigned long)species+1, (unsigned long)groupEntry.species, (unsigned long)groupEntry.group);
    // #endif

    return groupEntry;

}

static void GetGroupRange(u16 group, enum RandomizerSpeciesMode mode, u16 *resultMin, u16 *resultMax)
{
    if (group == GROUP_INVALID)
    {
        *resultMax = *resultMin = group;
        return;
    }

    // BST mode: species can randomize to species with similar BST.
    if (mode == MON_RANDOM_BST)
    {
        // Choose a 10.24% range around the base BST.
        s32 base, minScaled, maxScaled;
        base = group * 1024;
        minScaled = (base - group * 100) / 1024;
        maxScaled = (base + group * 100) / 1024;
        *resultMin = (u16)max(minScaled, 0);
        *resultMax =(u16)min(maxScaled, GROUP_INVALID-1);
    }
    else
    {
        *resultMax = *resultMin = group;
    }
}

static void GetIndicesFromGroupRange(const struct SpeciesTable *table, u16 minGroup, u16 maxGroup, u16 *start, u16 *end)
{
    u16 index, leftBound, rightBound, maxRightBound;
    maxRightBound = RANDOMIZER_SPECIES_COUNT-1;
    maxGroup = min(0xFFFEu, maxGroup);
    minGroup = min(0xFFFEu, minGroup);
    leftBound = 0;
    rightBound = RANDOMIZER_SPECIES_COUNT-1;
    // Do leftmost binary search to find the lower limit.
    while (leftBound < rightBound)
    {
        u16 leftFoundGroup;
        index = (leftBound + rightBound) / 2;
        leftFoundGroup = table->groupData[index];
        if (leftFoundGroup < minGroup)
            leftBound = index + 1;
        else
        {
            if (leftFoundGroup > maxGroup)
                maxRightBound = index;
            rightBound = index;
        }
    }
    *start = leftBound;

    rightBound = maxRightBound;

    // Do rightmost binary search to find the upper limit.
    while (leftBound < rightBound)
    {
        index = (leftBound + rightBound) / 2;
        if (table->groupData[index] > maxGroup)
            rightBound = index;
        else
            leftBound = index + 1;
    }
    *end = rightBound - 1;
}

struct RamSpeciesTable
{
    enum RandomizerSpeciesMode mode;
    bool16 tableInitialized;
    struct SpeciesTable speciesTable;
};

EWRAM_DATA static struct RamSpeciesTable sRamSpeciesTable = {0};

static void FillSpeciesGroupsRandom(struct SpeciesTable* entries)
{
    u16 i;
    for (i = 0; i < RANDOMIZER_SPECIES_COUNT; i++)
    {
        entries->groupIndexToSpecies[i] = i;
        if (IsSpeciesPermitted(i))
            entries->groupData[i] = 0;
        else
            entries->groupData[i] = GROUP_INVALID;
    }
}

static void FillSpeciesGroupsBST(struct SpeciesTable* entries)
{
    u16 i;
    for(i = 0; i < RANDOMIZER_SPECIES_COUNT; i++)
    {
        entries->groupIndexToSpecies[i] = i;
        if (IsSpeciesPermitted(i))
            entries->groupData[i] = GetOriginalBaseStatTotal(i);
        else
            entries->groupData[i] = GROUP_INVALID;
    }
}

static void FillSpeciesGroupsLegendary(struct SpeciesTable* entries)
{
    u16 i;
    for(i = 0; i < RANDOMIZER_SPECIES_COUNT; i++)
    {
        entries->groupIndexToSpecies[i] = i;
        if (!IsSpeciesPermitted(i))
            entries->groupData[i] = GROUP_INVALID;
        else
            entries->groupData[i] = IsSpeciesLegendaryAny(i);
    }
}

static void FillSpeciesGroupsTier(struct SpeciesTable* entries)
{
    u16 i;
    for(i = 0; i < RANDOMIZER_SPECIES_COUNT; i++)
    {
        entries->groupIndexToSpecies[i] = i;
        if (!IsSpeciesPermitted(i))
            entries->groupData[i] = GROUP_INVALID;
        else
            entries->groupData[i] = GetSpeciesTier(i);
    }
}

// This is a list of baby Pokémon that should not cause their evolution
// to count as an evolved pokemon.
// XXX: put this somewhere else?
static const enum Species sPreevolutionBabyMons[] =
{
    // SPECIES_PICHU,
    SPECIES_CLEFFA,
    SPECIES_IGGLYBUFF,
    // SPECIES_TYROGUE,
    // SPECIES_SMOOCHUM,
    // SPECIES_ELEKID,
    // SPECIES_MAGBY,
    // SPECIES_AZURILL,
    // SPECIES_WYNAUT,
    SPECIES_BUDEW,
    // SPECIES_CHINGLING,
    // SPECIES_BONSLY,
    // SPECIES_MIME_JR,
    // SPECIES_HAPPINY,
    // SPECIES_MUNCHLAX,
    // SPECIES_MANTYKE,
};

#define EVO_GROUP_LEGENDARY 0x81
#define EVO_GROUP_NO_EVO    (RANDOMIZER_MAX_EVO_STAGES + 1)

// Call on enabled species only
static void MarkEvolutions(struct SpeciesTable *entries, enum Species species, u16 evoStage)
{
    const struct Evolution *evos;

    entries->groupIndexToSpecies[species] = species;
    entries->groupData[species] = IsSpeciesPermitted(species) ? evoStage : GROUP_INVALID;
    if (evoStage == RANDOMIZER_MAX_EVO_STAGES)
        return;

    evos = GetSpeciesEvolutions(species);
    for (u32 i = 0; evos != NULL && evos[i].method != EVOLUTIONS_END; i++)
    {
        enum Species target = evos[i].targetSpecies;

        // Evolved legendaries keep their own group
        if (target >= RANDOMIZER_SPECIES_COUNT || gSpeciesInfo[target].baseHP == 0 || IsSpeciesLegendaryAny(target))
            continue;
        if (!IsSpeciesPermitted(target)
         || entries->groupIndexToSpecies[target] == 0
         || entries->groupData[target] == EVO_GROUP_NO_EVO
         || entries->groupData[target] <= evoStage)
            MarkEvolutions(entries, target, evoStage + 1);
    }
}

static void FillSpeciesGroupsEvolution(struct SpeciesTable* entries)
{
    u16 i;

    // Step 0: zero everything
    memset(entries, 0, sizeof(sRamSpeciesTable.speciesTable));

    // Step 1: pre-visit the special babies, and mark them as basic mons.
    for (i = 0; i < ARRAY_COUNT(sPreevolutionBabyMons); i++)
    {
        enum Species babyMonIndex = sPreevolutionBabyMons[i];
        entries->groupIndexToSpecies[babyMonIndex] = babyMonIndex;
        if(IsSpeciesPermitted(babyMonIndex))
            entries->groupData[babyMonIndex] = 0;
        else
            entries->groupData[babyMonIndex] = GROUP_INVALID;
    }

    for(i = 0; i < RANDOMIZER_SPECIES_COUNT; i++)
    {
        if (entries->groupIndexToSpecies[i] == 0)
        {
            // This entry hasn't been visited yet, so we don't know if it evolves.
            entries->groupIndexToSpecies[i] = i;
            if (!IsSpeciesPermitted(i)) // This shouldn't show up in randomization.
            {
                if (gSpeciesInfo[i].baseHP != 0)
                    MarkEvolutions(entries, i, 0);
                else
                    entries->groupData[i] = GROUP_INVALID;
            }
            else if (IsSpeciesLegendaryAny(i)) // Legendaries get their own group.
            {
                entries->groupData[i] = EVO_GROUP_LEGENDARY;
            }
            else
            {
                const struct Evolution *evos = GetSpeciesEvolutions(i);
                if (evos == NULL || evos->method == EVOLUTIONS_END)
                    entries->groupData[i] = EVO_GROUP_NO_EVO;
                else // There are evolutions! Let's check it out.
                    MarkEvolutions(entries, i, 0);
            }
        }
    }
}

static inline u16 LeftChildIndex(u16 index)
{
    return 2*index + 1;
}

static inline void SwapSpeciesAndGroup(struct SpeciesTable* table, u16 indexA, u16 indexB)
{
    u16 temp;
    SWAP(table->groupData[indexA], table->groupData[indexB], temp);
    SWAP(table->groupIndexToSpecies[indexA], table->groupIndexToSpecies[indexB], temp);
}

static void BuildRandomizerSpeciesTable(enum RandomizerSpeciesMode mode)
{
    u16 i, start, end;
    struct SpeciesTable* speciesTable;

    sRamSpeciesTable.tableInitialized = TRUE;
    sRamSpeciesTable.mode = mode;
    speciesTable = &sRamSpeciesTable.speciesTable;

    switch(mode)
    {
        case MON_RANDOM_LEGEND_AWARE:
            FillSpeciesGroupsLegendary(speciesTable);
            break;
        case MON_RANDOM_BST:
            FillSpeciesGroupsBST(speciesTable);
            break;
        case MON_RANDOM_TIER:
            FillSpeciesGroupsTier(speciesTable);
            break;
        case MON_EVOLUTION:
            FillSpeciesGroupsEvolution(speciesTable);
            break;
        case MON_RANDOM:
        default:
            FillSpeciesGroupsRandom(speciesTable);
    }

    // Heap sort the table.
    start = RANDOMIZER_SPECIES_COUNT/2;
    end = RANDOMIZER_SPECIES_COUNT-1;

    while (end > 1)
    {
        u16 root;
        if (start > 0)
            start = start - 1;
        else
        {
            end = end - 1;
            SwapSpeciesAndGroup(speciesTable, end, 0);
        }
        root = start;
        while(LeftChildIndex(root) < end)
        {
            u16 child;
            child = LeftChildIndex(root);

            if (child+1 < end
                && speciesTable->groupData[child] < speciesTable->groupData[child+1])
            {
                child = child + 1;
            }

            if (speciesTable->groupData[root] < speciesTable->groupData[child])
            {
                SwapSpeciesAndGroup(speciesTable, root, child);
                root = child;
            }
            else
                break;
        }
    }


    // Build the species index. This is needed for getting a group from a species.
    for (i = 0; i < RANDOMIZER_SPECIES_COUNT; i++)
    {
        enum Species targetIndex = speciesTable->groupIndexToSpecies[i];
        speciesTable->speciesToGroupIndex[targetIndex] = i;
    }
}

static const struct SpeciesTable* GetSpeciesTable(enum RandomizerSpeciesMode mode)
{
    if (!sRamSpeciesTable.tableInitialized || mode != sRamSpeciesTable.mode )
        BuildRandomizerSpeciesTable(mode);

    return &sRamSpeciesTable.speciesTable;
}

#define LEARN_TIME_POOL_COUNT   ((DAMAGE_CATEGORY_STATUS + 1) * LEARN_TIME_COUNT)

// Allowed moves sorted by category, then learnTime
struct LearnTimeMovePools
{
    bool16 initialized;
    u16 poolStart[LEARN_TIME_POOL_COUNT + 1];
    enum Move moves[MOVES_COUNT];
};

EWRAM_DATA static struct LearnTimeMovePools sLearnTimeMovePools = {0};

// Holds the last species only, cleared by PreloadRandomizationTables
struct LearnsetBiasInfo
{
    bool8 valid;
    bool8 hasStatWeights;
    enum Species species;
    u32 stabTypes; // One bit per move type
    u32 partialStabTypes;
    u32 categoryWeights[DAMAGE_CATEGORY_STATUS + 1];
};

EWRAM_DATA static struct LearnsetBiasInfo sLearnsetBiasInfo = {0};

static inline u32 GetLearnTimePoolId(enum DamageCategory category, enum LearnTime learnTime)
{
    return category * LEARN_TIME_COUNT + learnTime;
}

static void BuildLearnTimeMovePools(void)
{
    u16 nextSlot[LEARN_TIME_POOL_COUNT];
    u32 i, move;

    memset(sLearnTimeMovePools.poolStart, 0, sizeof(sLearnTimeMovePools.poolStart));
    for (move = MOVE_NONE + 1; move < MOVES_COUNT; move++)
    {
        if (isMoveAllowed(move))
            sLearnTimeMovePools.poolStart[GetLearnTimePoolId(GetMoveCategory(move), GetMoveLearnTime(move)) + 1]++;
    }

    for (i = 0; i < LEARN_TIME_POOL_COUNT; i++)
    {
        sLearnTimeMovePools.poolStart[i + 1] += sLearnTimeMovePools.poolStart[i];
        nextSlot[i] = sLearnTimeMovePools.poolStart[i];
    }

    for (move = MOVE_NONE + 1; move < MOVES_COUNT; move++)
    {
        if (isMoveAllowed(move))
            sLearnTimeMovePools.moves[nextSlot[GetLearnTimePoolId(GetMoveCategory(move), GetMoveLearnTime(move))]++] = move;
    }

    sLearnTimeMovePools.initialized = TRUE;
}

// One bit per species
#define SPECIES_BITS_SIZE DIV_ROUND_UP(RANDOMIZER_SPECIES_COUNT, 32)

static void FindSpeciesWithPreEvolutions(u32 *hasPreEvolution)
{
    for (u32 species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        const struct Evolution *evolutions;

        if (!IsSpeciesEnabled(species))
            continue;
        evolutions = GetSpeciesEvolutions(species);
        for (u32 i = 0; evolutions != NULL && evolutions[i].method != EVOLUTIONS_END; i++)
        {
            enum Species target = evolutions[i].targetSpecies;
            if (target < RANDOMIZER_SPECIES_COUNT && target != species && IsSpeciesEnabled(target))
                hasPreEvolution[target / 32] |= 1u << (target % 32);
        }
    }
}

static inline bool32 HasPreEvolution(const u32 *hasPreEvolution, enum Species species)
{
    return (hasPreEvolution[species / 32] & (1u << (species % 32))) != 0;
}

// Depends on the seed, rebuilt whenever a save is loaded
struct RandomizedTypeTable
{
    bool16 initialized;
    enum Type types[RANDOMIZER_SPECIES_COUNT][2];
};

EWRAM_DATA static struct RandomizedTypeTable sRandomizedTypes = {0};

#define TYPE_NOT_SET 0xFF

STATIC_ASSERT(NUMBER_OF_MON_TYPES <= 32, TypeGroupsFitInUsedGroupsMask);

// Original type -> randomized type pairs for a family (or a species in TYPES_PER_SPECIES)
struct TypeSwap
{
    struct Sfc32State state;
    u32 usedGroups;
    u8 count;
    enum Type originalTypes[NUMBER_OF_MON_TYPES];
    enum Type newTypes[NUMBER_OF_MON_TYPES];
};

enum Type GetRandomizerTypeGroup(enum Type type)
{
    return sRandomizerTypeGroups[type] != TYPE_NONE ? sRandomizerTypeGroups[type] : type;
}

static enum Type GetPairedType(const struct TypeSwap *swap, enum Type originalType)
{
    for (u32 i = 0; i < swap->count; i++)
    {
        if (swap->originalTypes[i] == originalType)
            return swap->newTypes[i];
    }
    return TYPE_NOT_SET;
}

static void AddTypeSwapPair(struct TypeSwap *swap, enum Type originalType, enum Type newType)
{
    swap->originalTypes[swap->count] = originalType;
    swap->newTypes[swap->count] = newType;
    swap->count++;
    swap->usedGroups |= 1u << GetRandomizerTypeGroup(newType);
}

static inline bool32 IsTypeGroupUsed(const struct TypeSwap *swap, enum Type type)
{
    return (swap->usedGroups & (1u << GetRandomizerTypeGroup(type))) != 0;
}

// Cannot pick two sub-types from the same family (e.g., Terra and Sand)
static enum Type GetSwappedType(struct TypeSwap *swap, enum Type originalType)
{
    enum Type newType = GetPairedType(swap, originalType);
    u32 roll, total = 0;

    if (newType != TYPE_NOT_SET)
        return newType;

    for (newType = 0; newType < NUMBER_OF_MON_TYPES; newType++)
    {
        if (!IsTypeGroupUsed(swap, newType))
            total += sRandomizerTypeWeights[newType];
    }
    if (total == 0)
        return originalType;

    roll = RandomizerNextRange(&swap->state, total);
    for (newType = 0; newType < NUMBER_OF_MON_TYPES; newType++)
    {
        if (IsTypeGroupUsed(swap, newType))
            continue;
        if (roll < sRandomizerTypeWeights[newType])
            break;
        roll -= sRandomizerTypeWeights[newType];
    }

    AddTypeSwapPair(swap, originalType, newType);
    return newType;
}

bool32 IsTypeRandomizerBanned(enum Species species)
{
    enum Species baseSpecies = GET_BASE_SPECIES_ID(species);

    for (u32 i = 0; i < ARRAY_COUNT(sTypeRandomizerExcludedSpecies); i++)
    {
        if (baseSpecies == sTypeRandomizerExcludedSpecies[i])
            return TRUE;
    }
    return FALSE;
}

static void SetRandomizedSpeciesTypes(struct TypeSwap *swap, enum Species species)
{
    const enum Type *types = gSpeciesInfo[species].types;

    if (IsTypeRandomizerBanned(species) || sRandomizerTypeWeights[types[0]] == 0 || sRandomizerTypeWeights[types[1]] == 0)
    {
        sRandomizedTypes.types[species][0] = types[0];
        sRandomizedTypes.types[species][1] = types[1];
        return;
    }
    sRandomizedTypes.types[species][0] = GetSwappedType(swap, types[0]);
    sRandomizedTypes.types[species][1] = GetSwappedType(swap, types[1]);
}

static void SetFamilyTypes(struct TypeSwap *swap, enum Species species, bool32 followEvolutions);

static void SetFormTypes(struct TypeSwap *swap, enum Species form, bool32 followEvolutions)
{
    const struct Evolution *evolutions;

    if (form >= RANDOMIZER_SPECIES_COUNT || sRandomizedTypes.types[form][0] != TYPE_NOT_SET)
        return;
    SetRandomizedSpeciesTypes(swap, form);

    if (!followEvolutions)
        return;
    evolutions = GetSpeciesEvolutions(form);
    if (evolutions == NULL)
        return;
    for (u32 i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
    {
        enum Species target = evolutions[i].targetSpecies;
        if (target < RANDOMIZER_SPECIES_COUNT && IsSpeciesEnabled(target))
            SetFamilyTypes(swap, target, TRUE);
    }
}

// Forms share a swap, and so do evolutions in TYPES_PER_FAMILY
// Call on enabled species only
static void SetFamilyTypes(struct TypeSwap *swap, enum Species species, bool32 followEvolutions)
{
    const u16 *forms;
    enum Species baseSpecies = GET_BASE_SPECIES_ID(species);

    if (IsSpeciesEnabled(baseSpecies))
    {
        forms = GetSpeciesFormTable(baseSpecies);
        for (u32 i = 0; forms != NULL && forms[i] != FORM_SPECIES_END; i++)
            SetFormTypes(swap, forms[i], followEvolutions);
        SetFormTypes(swap, baseSpecies, followEvolutions);
    }
    // For forms that aren't included in form table (such as Megas that have been converted to evolutions)
    SetFormTypes(swap, species, followEvolutions);
}

// Lets a form handled on its own match its base species
static void AddSpeciesToTypeSwap(struct TypeSwap *swap, enum Species species)
{
    if (IsTypeRandomizerBanned(species))
        return;

    for (u32 i = 0; i < 2; i++)
    {
        enum Type originalType = gSpeciesInfo[species].types[i];

        if (sRandomizerTypeWeights[originalType] != 0 && GetPairedType(swap, originalType) == TYPE_NOT_SET)
            AddTypeSwapPair(swap, originalType, sRandomizedTypes.types[species][i]);
    }
}

static void BuildRandomizedTypeTable(void)
{
    u32 hasPreEvolution[SPECIES_BITS_SIZE] = {0};
    bool32 perFamily = (GetRandomizerMode(RANDOMIZER_MODE_TYPES) == TYPES_PER_FAMILY);
    u32 species, pass;

    // Disabled species and SPECIES_NONE keep their vanilla types
    for (species = SPECIES_NONE; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        bool32 enabled = species != SPECIES_NONE && IsSpeciesEnabled(species);
        sRandomizedTypes.types[species][0] = enabled ? TYPE_NOT_SET : gSpeciesInfo[species].types[0];
        sRandomizedTypes.types[species][1] = enabled ? TYPE_NOT_SET : gSpeciesInfo[species].types[1];
    }

    if (perFamily)
        FindSpeciesWithPreEvolutions(hasPreEvolution);

    // Pass 0 starts each family from its first stage, pass 1 catches anything left
    for (pass = 0; pass < 2; pass++)
    {
        for (species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
        {
            struct TypeSwap swap = {0};
            enum Species baseSpecies;

            if (sRandomizedTypes.types[species][0] != TYPE_NOT_SET)
                continue;
            baseSpecies = GET_BASE_SPECIES_ID(species);
            if (pass == 0 && (baseSpecies != species || HasPreEvolution(hasPreEvolution, species)))
                continue;

            swap.state = RandomizerRandSeed(RANDOMIZER_REASON_SPECIES_TYPE, species, 0);
            if (baseSpecies != species && baseSpecies < RANDOMIZER_SPECIES_COUNT && sRandomizedTypes.types[baseSpecies][0] != TYPE_NOT_SET)
                AddSpeciesToTypeSwap(&swap, baseSpecies);
            SetFamilyTypes(&swap, species, perFamily);
        }
    }

    sRandomizedTypes.initialized = TRUE;
}

#define RANDOMIZER_STARTER_COUNT 3

// Rolled once per save load, GetStarterPokemon is called on every cursor move
struct StarterCache
{
    bool8 valid;
    u16 originals[RANDOMIZER_STARTER_COUNT];
    u16 starters[RANDOMIZER_STARTER_COUNT];
};

EWRAM_DATA static struct StarterCache sStarterCache = {0};

#define BASE_STAT_CACHE_SIZE 16

struct BaseStatCacheEntry
{
    enum Species species;
    u8 stats[NUM_STATS];
};

struct RandomizedBaseStatTables
{
    bool8 firstStagesBuilt;
    u8 nextCacheEntry;
    enum Species firstStages[RANDOMIZER_SPECIES_COUNT]; // Each species' first evolution stage
    struct BaseStatCacheEntry cache[BASE_STAT_CACHE_SIZE];
};

EWRAM_DATA static struct RandomizedBaseStatTables sRandomizedBaseStats = {0};

// Forms with the same stats as their base share its spread (e.g., Vivillon patterns)
static enum Species GetSharedStatsSpecies(enum Species species)
{
    enum Species baseSpecies;

    if (!IsSpeciesEnabled(species))
        return species;
    baseSpecies = GET_BASE_SPECIES_ID(species);
    if (baseSpecies != species && IsSpeciesEnabled(baseSpecies) && HasSameOriginalBaseStats(species, baseSpecies))
        return baseSpecies;
    return species;
}

static void BuildFirstStagesTable(void)
{
    enum Species *roots = sRandomizedBaseStats.firstStages;
    u32 species, depth;

    // Point each species at its pre-evolution...
    for (species = SPECIES_NONE; species < RANDOMIZER_SPECIES_COUNT; species++)
        roots[species] = species;
    for (species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        const struct Evolution *evolutions;

        if (!IsSpeciesEnabled(species))
            continue;
        evolutions = GetSpeciesEvolutions(species);
        for (u32 i = 0; evolutions != NULL && evolutions[i].method != EVOLUTIONS_END; i++)
        {
            enum Species target = evolutions[i].targetSpecies;
            if (target < RANDOMIZER_SPECIES_COUNT && target != species && roots[target] == target)
                roots[target] = species;
        }
    }

    // ...then follow each chain back to its first stage (e.g., Obstagoon -> Galarian Linoone -> Linoone)
    for (species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        u32 root = GetSharedStatsSpecies(species);
        for (depth = 0; depth < RANDOMIZER_MAX_EVO_STAGES * 2 && roots[root] != root; depth++)
            root = GetSharedStatsSpecies(roots[root]);
        roots[species] = root;
    }

    sRandomizedBaseStats.firstStagesBuilt = TRUE;
}

void GetRandomizerBaseStatLimits(u32 total, u32 *floors, u32 *caps)
{
    u32 highWeight; // 0 = low limits, 256 = high limits

    if (total <= BASE_STAT_LIMITS_LOW_BST)
        highWeight = 0;
    else if (total >= BASE_STAT_LIMITS_HIGH_BST)
        highWeight = 256;
    else
        highWeight = (total - BASE_STAT_LIMITS_LOW_BST) * 256 / (BASE_STAT_LIMITS_HIGH_BST - BASE_STAT_LIMITS_LOW_BST);

    for (u32 stat = 0; stat < NUM_STATS; stat++)
    {
        floors[stat] = sBaseStatLimitsLow[stat].floor + ((sBaseStatLimitsHigh[stat].floor - sBaseStatLimitsLow[stat].floor) * highWeight + 128) / 256;
        caps[stat] = sBaseStatLimitsLow[stat].cap + ((sBaseStatLimitsHigh[stat].cap - sBaseStatLimitsLow[stat].cap) * highWeight + 128) / 256;
    }
}

// Coprime to 720 (6!), any stride visits every ordering
static const u8 sStatOrderStrides[] = {1, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 49, 53, 59};

// Chooses closest order if there are no legal orderings and shifts stats to match the cap
static void ShuffleBaseStats(struct Sfc32State *state, u8 *stats, const u32 *floors, const u32 *caps)
{
    u8 vanilla[NUM_STATS];
    const u8 *bestOrder;
    u32 start = RandomizerNextRange(state, NUM_STAT_ORDERS);
    u32 stride = sStatOrderStrides[RandomizerNextRange(state, ARRAY_COUNT(sStatOrderStrides))];
    u32 stat, bestMiss = UINT32_MAX, total = 0, shuffledTotal = 0;
    u32 index = start, bestIndex = start;
    u8 misses[NUM_STATS][NUM_STATS];

    memcpy(vanilla, stats, NUM_STATS);
    for (stat = 0; stat < NUM_STATS; stat++)
    {
        for (u32 from = 0; from < NUM_STATS; from++)
        {
            u32 value = vanilla[from];
            misses[stat][from] = value < floors[stat] ? floors[stat] - value : value > caps[stat] ? value - caps[stat] : 0;
        }
    }
    for (u32 i = 0; i < NUM_STAT_ORDERS && bestMiss != 0; i++)
    {
        // order[stat] is the stat whose value moves to stat
        const u8 *order = sStatOrders[index];
        u32 miss = 0;

        for (stat = 0; stat < NUM_STATS; stat++)
            miss += misses[stat][order[stat]];
        if (miss < bestMiss)
        {
            bestMiss = miss;
            bestIndex = index;
        }
        index += stride;
        if (index >= NUM_STAT_ORDERS)
            index -= NUM_STAT_ORDERS;
    }
    bestOrder = sStatOrders[bestIndex];

    for (stat = 0; stat < NUM_STATS; stat++)
    {
        total += vanilla[stat];
        stats[stat] = max(floors[stat], min(caps[stat], vanilla[bestOrder[stat]]));
        shuffledTotal += stats[stat];
    }

    // Fix the total using the highest stats
    while (shuffledTotal < total)
    {
        u32 highest = NUM_STATS;
        for (stat = 0; stat < NUM_STATS; stat++)
        {
            if (stats[stat] < caps[stat] && (highest == NUM_STATS || stats[stat] > stats[highest]))
                highest = stat;
        }
        stats[highest]++;
        shuffledTotal++;
    }
    while (shuffledTotal > total)
    {
        u32 highest = NUM_STATS;
        for (stat = 0; stat < NUM_STATS; stat++)
        {
            if (stats[stat] > floors[stat] && (highest == NUM_STATS || stats[stat] > stats[highest]))
                highest = stat;
        }
        stats[highest]--;
        shuffledTotal--;
    }
}

// Stats outside their floor or cap are clamped and the rest is re-spread
static void SetRandomizedBaseStats(enum Species species, u8 *stats)
{
    u32 floors[NUM_STATS], caps[NUM_STATS], weights[NUM_STATS], newStats[NUM_STATS];
    bool32 clamped[NUM_STATS] = {FALSE};
    u32 stat, total = 0, floorTotal = 0, capTotal = 0, newTotal = 0;
    enum Species seedSpecies = species;
    const struct BaseStatSpreadPreset *preset;
    struct Sfc32State state;

    for (stat = 0; stat < NUM_STATS; stat++)
    {
        stats[stat] = GetOriginalBaseStat(species, stat);
        total += stats[stat];
    }

    for (u32 i = 0; i < ARRAY_COUNT(sBaseStatRandomizerExcludedSpecies); i++)
    {
        if (species == sBaseStatRandomizerExcludedSpecies[i])
            return;
    }

    GetRandomizerBaseStatLimits(total, floors, caps);
    // Force hard-coded 1 HP
    if (stats[STAT_HP] == 1)
        floors[STAT_HP] = caps[STAT_HP] = 1;
    for (stat = 0; stat < NUM_STATS; stat++)
    {
        floorTotal += floors[stat];
        capTotal += caps[stat];
    }
    if (floorTotal > total || capTotal < total)
        return; // Limits can't fit this BST, keep vanilla stats

    if (GetRandomizerMode(RANDOMIZER_MODE_BASE_STATS) == BASE_STATS_PER_FAMILY)
    {
        if (!sRandomizedBaseStats.firstStagesBuilt)
            BuildFirstStagesTable();
        seedSpecies = sRandomizedBaseStats.firstStages[species];
    }

    state = RandomizerRandSeed(RANDOMIZER_REASON_BASE_STATS, seedSpecies, 0);
    if (GetRandomizerMode(RANDOMIZER_MODE_BASE_STAT_SPREAD) == BASE_STAT_SPREAD_SHUFFLE)
    {
        ShuffleBaseStats(&state, stats, floors, caps);
        return;
    }

    preset = &sBaseStatSpreadPresets[GetRandomizerMode(RANDOMIZER_MODE_BASE_STAT_SPREAD)];
    for (stat = 0; stat < NUM_STATS; stat++)
    {
        weights[stat] = preset->weightMin + RandomizerNextRange(&state, preset->weightMax - preset->weightMin + 1);
        if (preset->squared)
            weights[stat] *= weights[stat];
    }

    // Clamp stats under their floor first, then stats over their cap
    for (u32 pass = 0; pass < NUM_STATS; pass++)
    {
        u32 left = total, weightTotal = 0;
        bool32 clampedAny = FALSE;

        for (stat = 0; stat < NUM_STATS; stat++)
        {
            if (clamped[stat])
                left -= newStats[stat];
            else
                weightTotal += weights[stat];
        }
        if (weightTotal == 0)
            break;

        for (stat = 0; stat < NUM_STATS; stat++)
        {
            if (!clamped[stat] && left * weights[stat] < floors[stat] * weightTotal)
            {
                newStats[stat] = floors[stat];
                clamped[stat] = clampedAny = TRUE;
            }
        }
        if (!clampedAny)
        {
            for (stat = 0; stat < NUM_STATS; stat++)
            {
                if (!clamped[stat] && left * weights[stat] > caps[stat] * weightTotal)
                {
                    newStats[stat] = caps[stat];
                    clamped[stat] = clampedAny = TRUE;
                }
            }
        }
        if (!clampedAny)
        {
            for (stat = 0; stat < NUM_STATS; stat++)
            {
                if (!clamped[stat])
                    newStats[stat] = left * weights[stat] / weightTotal;
            }
            break;
        }
    }

    // Hand out rounding leftovers to the highest weighted stat with room
    for (stat = 0; stat < NUM_STATS; stat++)
        newTotal += newStats[stat];
    while (newTotal < total)
    {
        u32 heaviest = NUM_STATS;
        for (stat = 0; stat < NUM_STATS; stat++)
        {
            if (newStats[stat] < caps[stat] && (heaviest == NUM_STATS || weights[stat] > weights[heaviest]))
                heaviest = stat;
        }
        newStats[heaviest]++;
        newTotal++;
    }
    while (newTotal > total)
    {
        u32 lightest = NUM_STATS;
        for (stat = 0; stat < NUM_STATS; stat++)
        {
            if (newStats[stat] > floors[stat] && (lightest == NUM_STATS || weights[stat] < weights[lightest]))
                lightest = stat;
        }
        newStats[lightest]--;
        newTotal--;
    }

    for (stat = 0; stat < NUM_STATS; stat++)
        stats[stat] = newStats[stat];
}

void PreloadRandomizationTables(void)
{
    GetSpeciesTable(GetRandomizerMode(RANDOMIZER_MODE_SPECIES));
    if (!sLearnTimeMovePools.initialized && (GetRandomizerMode(RANDOMIZER_MODE_LEARNSET) == LEARNSET_LEARN_TIME || GetRandomizerMode(RANDOMIZER_MODE_LEARNSET_BIAS)))
        BuildLearnTimeMovePools();

    sRandomizedTypes.initialized = FALSE;
    if (IsRandomizerFeatureEnabled(RANDOMIZER_FEATURE_TYPES))
        BuildRandomizedTypeTable();

    sStarterCache.valid = FALSE;
    sLearnsetBiasInfo.valid = FALSE;

    for (u32 i = 0; i < BASE_STAT_CACHE_SIZE; i++)
        sRandomizedBaseStats.cache[i].species = SPECIES_NONE;
    sRandomizedBaseStats.firstStagesBuilt = FALSE;
    if (IsRandomizerFeatureEnabled(RANDOMIZER_FEATURE_BASE_STATS) && GetRandomizerMode(RANDOMIZER_MODE_BASE_STATS) == BASE_STATS_PER_FAMILY)
        BuildFirstStagesTable();
}

static enum Species RandomizeMonTableLookup(struct Sfc32State* state, enum RandomizerSpeciesMode mode, enum Species species)
{
    u16 minGroup, maxGroup, originalGroup, resultIndex;
    u16 minIndex, maxIndex;
    const struct SpeciesTable *table;

    table = GetSpeciesTable(mode);
    originalGroup = GetSpeciesGroup(table, species);

    if (originalGroup == GROUP_INVALID)
        return species;

    GetGroupRange(originalGroup, mode, &minGroup, &maxGroup);
    GetIndicesFromGroupRange(table, minGroup, maxGroup, &minIndex, &maxIndex);
    resultIndex = RandomizerNextRange(state, maxIndex - minIndex + 1) + minIndex;
    return table->groupIndexToSpecies[resultIndex];
}

static enum Species RandomizeMonFromSeed(struct Sfc32State *state, enum RandomizerSpeciesMode mode, enum Species species)
{
    if (!IsSpeciesPermitted(species))
        return species;

    if (mode >= MON_MODE_COUNT)
        mode = MON_RANDOM;

    return RandomizeMonTableLookup(state, mode, species);

}

// Fills an array with count Pokémon, with no repeats.
void GetUniqueMonList(enum RandomizerReason reason, enum RandomizerSpeciesMode mode, u32 seed1, u16 seed2, u8 count, const u16 *originalSpecies, u16 *resultSpecies)
{
    u32 i;
    enum Species curMon;
    u32 seenMonBitVector[(RANDOMIZER_SPECIES_COUNT-1)/32+1] = {};
    struct Sfc32State state = RandomizerRandSeed(reason, seed1, seed2);

    for (i = 0; i < count; i++)
    {
        enum Species curOriginal = originalSpecies[i];
        bool32 foundNextMon = FALSE;
        if (!IsSpeciesPermitted(curOriginal))
        {
            // If there's non-permitted Pokémon in here, something is wrong.
            // Just pass them through without marking.
            resultSpecies[i] = curOriginal;
            continue;
        }

        // Find the next mon.
        while (!foundNextMon)
        {
            u16 wordIndex, adjustedCurMon;
            u32 bitVectorWord;
            u8 bitIndex;

            // Generate a Pokémon. If it has already been generated, keep generating new ones
            // until one that hasn't been seen is picked.

            curMon = RandomizeMonFromSeed(&state, mode, curOriginal);

            // Compute the bit address of this mon.
            adjustedCurMon = curMon - 1;
            wordIndex = adjustedCurMon / 32;
            bitIndex = adjustedCurMon & 31;
            bitVectorWord = seenMonBitVector[wordIndex];

            // If set, this mon has been seen already.
            if (bitVectorWord & (1 << bitIndex))
                continue;

            bitVectorWord |= 1 << bitIndex;
            seenMonBitVector[wordIndex] = bitVectorWord;
            foundNextMon = TRUE;
        }
        resultSpecies[i] = curMon;
    }
}

static enum Species ChooseRandomForm(struct Sfc32State *state, enum Species baseSpecies)
{
    const u16 *formsTable = gSpeciesInfo[baseSpecies].formSpeciesIdTable;
    if (formsTable)
    {
        u32 formCount = 0;
        while (formsTable[formCount] != FORM_SPECIES_END)
        {
            formCount++;
        }
        return formsTable[RandomizerNextRange(state, formCount)];
    }

    return baseSpecies;
}

static enum Species GetFormFromRareFormInfo(struct Sfc32State *state, const struct RandomizerRareFormInfo *info)
{
    if (RandomizerNextRange(state, info->inverseRareFormChance) > 0)
        return info->commonForm;
    else
        return info->rareForm;
}

#define RANDOM_FROM_ARRAY(arr)  (arr[RandomizerNextRange(state, ARRAY_COUNT(arr))])
#define RARE_FORM(infoStruct)   (GetFormFromRareFormInfo(state, &infoStruct))
static enum Species ChooseFormSpecial(struct Sfc32State *state, enum Species baseSpecies)
{
    switch (baseSpecies) {
        // These species do entirely ordinary random form selection processes.
        // However, their form tables include forms that shouldn't normally be
        // selected, so they need to have special hard-coded form tables.
        case SPECIES_FLOETTE:
            return RANDOM_FROM_ARRAY(sFloetteFormChoices);
        case SPECIES_TAUROS_PALDEA_COMBAT:
            return RANDOM_FROM_ARRAY(sPaldeanTaurosFormChoices);
        case SPECIES_BASCULIN:
            return RANDOM_FROM_ARRAY(sBasculinFormChoices);
        case SPECIES_MINIOR:
            return RANDOM_FROM_ARRAY(sMiniorFormChoices);
        case SPECIES_DARMANITAN:
            return RANDOM_FROM_ARRAY(sDarmanitanFormChoices);
        case SPECIES_MEOWSTIC:
            return RANDOM_FROM_ARRAY(sMeowsticFormChoices);
        case SPECIES_TOXTRICITY:
            return RANDOM_FROM_ARRAY(sToxtricityFormChoices);
        case SPECIES_URSHIFU:
            return RANDOM_FROM_ARRAY(sUrshifuFormChoices);
        case SPECIES_TATSUGIRI:
            return RANDOM_FROM_ARRAY(sTatsugiriFormChoices);
        // These are species, first appearing in Gen 8, that have one common
        // form and one rare form.
        // Note that as Maushold can only appear in raid battles in Gen 9, it
        // normally does not behave this way in the wild, but for a randomizer
        // this seems like a reasonable choice.
        case SPECIES_MAUSHOLD:
            return RARE_FORM(sMausholdRareFormInfo);
        case SPECIES_SINISTEA:
            return RARE_FORM(sSinisteaRareFormInfo);
        case SPECIES_SINISTCHA:
            return RARE_FORM(sSinistchaRareFormInfo);
        case SPECIES_POLTEAGEIST:
            return RARE_FORM(sPolteageistRareFormInfo);
        case SPECIES_POLTCHAGEIST:
            return RARE_FORM(sPoltchageistRareFormInfo);
        case SPECIES_DUDUNSPARCE:
            return RARE_FORM(sDudunsparceRareFormInfo);
        default:
            return baseSpecies;
    }

}
#undef RANDOM_FROM_ARRAY
#undef RARE_FORM

static enum Species ChooseRandomizerForm(struct Sfc32State *state, enum Species species)
{
    switch (gSpeciesInfo[species].randomizerMode)
    {
        case MON_RANDOMIZER_RANDOM_FORM:
            return ChooseRandomForm(state, species);
        case MON_RANDOMIZER_SPECIAL_FORM:
            return ChooseFormSpecial(state, species);
        case MON_RANDOMIZER_NORMAL:
        default:
            return species;
    }
}

enum Species RandomizeMon(enum RandomizerReason reason, enum RandomizerSpeciesMode mode, u32 seed, enum Species species)
{
    enum Species resultSpecies;
    struct Sfc32State state;

    species = GetRandomizableSpecies(species);
    if (!IsSpeciesPermitted(species))
        return species;

    state = RandomizerRandSeed(reason, seed, species);

    resultSpecies = RandomizeMonFromSeed(&state, mode, species);
    return ChooseRandomizerForm(&state, resultSpecies);
}

// Fixed ~10% BST bands, similar BST mode's windows overlap
static void GetBstBand(u16 bst, u16 *bandMin, u16 *bandMax)
{
    u32 min = 1;

    while (min + max(min / 10, 1) <= bst)
        min += max(min / 10, 1);
    *bandMin = min;
    *bandMax = min + max(min / 10, 1) - 1;
}

#define WILD_SWAP_ROUNDS 4

// Seeded shuffle of [0, count) that never gives two indexes the same result
static u32 ShuffleWildIndex(struct Sfc32State *state, u32 index, u32 count)
{
    u32 keys[WILD_SWAP_ROUNDS];
    u32 mask = 1, bits = 0, shift, i;

    while (mask < count)
    {
        mask <<= 1;
        bits++;
    }
    mask--;
    shift = max((bits + 1) / 2, 1);
    for (i = 0; i < WILD_SWAP_ROUNDS; i++)
        keys[i] = _SFC32_Next_Stream(state, RANDOMIZER_STREAM);

    do
    {
        for (i = 0; i < WILD_SWAP_ROUNDS; i++)
        {
            index = (index * (keys[i] | 1)) & mask;
            index ^= (keys[i] >> 16) & mask;
            index ^= index >> shift;
        }
    } while (index >= count);
    return index;
}

// Each species gets one replacement that no other species shares
static enum Species GetWildReplacement(enum RandomizerSpeciesMode mode, enum Species species)
{
    const struct SpeciesTable *table;
    struct Sfc32State state;
    u16 index, group, minGroup, maxGroup, start, end;

    species = GetRandomizableSpecies(species);
    if (!IsSpeciesPermitted(species))
        return species;
    if (mode >= MON_MODE_COUNT)
        mode = MON_RANDOM;

    table = GetSpeciesTable(mode);
    index = table->speciesToGroupIndex[species];
    group = table->groupData[index];
    if (mode == MON_RANDOM_BST)
        GetBstBand(group, &minGroup, &maxGroup);
    else
        minGroup = maxGroup = group;
    GetIndicesFromGroupRange(table, minGroup, maxGroup, &start, &end);

    state = RandomizerRandSeed(RANDOMIZER_REASON_WILD_SWAP, start, SPECIES_NONE);
    index = start + ShuffleWildIndex(&state, index - start, end - start + 1);
    species = table->groupIndexToSpecies[index];
    if (gSpeciesInfo[species].randomizerMode == MON_RANDOMIZER_NORMAL)
        return species;

    state = RandomizerRandSeed(RANDOMIZER_REASON_WILD_SWAP, index, species);
    return ChooseRandomizerForm(&state, species);
}

enum Species RandomizeWildEncounter(enum Species species, u8 mapNum, u8 mapGroup, enum WildPokemonArea area, u8 slot)
{
    if (!IsRandomizerFeatureEnabled(RANDOMIZER_FEATURE_WILD_MON))
        return species;
    if (GetRandomizerMode(RANDOMIZER_MODE_WILD_ONE_TO_ONE))
        return GetWildReplacement(GetRandomizerMode(RANDOMIZER_MODE_SPECIES), species);

    // Randomization is done based on the map number, the WildPokemonArea, and the encounter slot.
    // This means a distinct species can appear in each encounter slot.
    u32 seed;
    seed = ((u32)mapGroup) << 24;
    seed |= ((u32)mapNum) << 16;
    seed |= ((u32)area) << 8;
    seed |= slot;

    return RandomizeMon(RANDOMIZER_REASON_WILD_ENCOUNTER, GetRandomizerMode(RANDOMIZER_MODE_SPECIES), seed, species);
}

bool8 isMoveAllowed(enum Move move) {
    return move < MOVES_COUNT && !RandomizerMovesBans[move] && GetMoveLearnTime(move) != LEARN_NEVER;
}

static void GetLearnTimePoolRange(enum DamageCategory category, enum LearnTime learnTime, u32 *start, u32 *end)
{
    // LEARN_NEVER moves draw from LEARN_VERY_EARLY through LEARN_UNIVERSAL
    if (learnTime == LEARN_NEVER)
    {
        *start = sLearnTimeMovePools.poolStart[GetLearnTimePoolId(category, LEARN_VERY_EARLY)];
        *end = sLearnTimeMovePools.poolStart[GetLearnTimePoolId(category, LEARN_SIGNATURE)];
    }
    else
    {
        *start = sLearnTimeMovePools.poolStart[GetLearnTimePoolId(category, learnTime)];
        *end = sLearnTimeMovePools.poolStart[GetLearnTimePoolId(category, learnTime) + 1];
    }
}

static enum Move RandomizeMoveByLearnTime(struct Sfc32State *state, enum Move move)
{
    u32 start, end;

    if (move == MOVE_NONE || move >= MOVES_COUNT)
        return move;

    if (!sLearnTimeMovePools.initialized)
        BuildLearnTimeMovePools();

    GetLearnTimePoolRange(GetMoveCategory(move), GetMoveLearnTime(move), &start, &end);
    if (start == end)
        return move;
    return sLearnTimeMovePools.moves[start + RandomizerNextRange(state, end - start)];
}

#define LEARNSET_BIAS_STAB_WEIGHT           8
#define LEARNSET_BIAS_PARTIAL_STAB_WEIGHT   4
#define LEARNSET_BIAS_MAX_TRIES             32

// Weights: Physical = Atk², Special = SpAtk², Status = Average²
// Returns FALSE for vanilla stats
static bool32 GetStatCategoryWeights(enum Species species, u32 *weights)
{
    u32 stats[NUM_STATS], average = 0;
    bool32 randomized = FALSE;

    if (!IsRandomizerFeatureEnabled(RANDOMIZER_FEATURE_BASE_STATS))
        return FALSE;
    for (u32 stat = 0; stat < NUM_STATS; stat++)
    {
        stats[stat] = RandomizeSpeciesBaseStat(species, stat);
        average += stats[stat];
        if (stats[stat] != GetOriginalBaseStat(species, stat))
            randomized = TRUE;
    }
    if (!randomized)
        return FALSE;

    average /= NUM_STATS;
    weights[DAMAGE_CATEGORY_PHYSICAL] = stats[STAT_ATK] * stats[STAT_ATK];
    weights[DAMAGE_CATEGORY_SPECIAL] = stats[STAT_SPATK] * stats[STAT_SPATK];
    weights[DAMAGE_CATEGORY_STATUS] = average * average;
    return TRUE;
}

static void UpdateLearnsetBiasInfo(enum Species species)
{
    struct LearnsetBiasInfo *info = &sLearnsetBiasInfo;
    enum Type types[2];

    if (info->valid && info->species == species)
        return;

    info->valid = TRUE;
    info->species = species;
    types[0] = RandomizeSpeciesType(species, 0);
    types[1] = RandomizeSpeciesType(species, 1);
    info->stabTypes = info->partialStabTypes = 0;
    for (enum Type moveType = 0; moveType < NUMBER_OF_MON_TYPES; moveType++)
    {
        if (TypeGivesSTAB(types[0], moveType) || TypeGivesSTAB(types[1], moveType))
            info->stabTypes |= 1u << moveType;
        else if (TypeGivesPartialSTAB(types[0], moveType) || TypeGivesPartialSTAB(types[1], moveType))
            info->partialStabTypes |= 1u << moveType;
    }
    info->hasStatWeights = GetStatCategoryWeights(species, info->categoryWeights);
}

static u32 GetTypeBiasWeight(enum Type moveType)
{
    if (sLearnsetBiasInfo.stabTypes & (1u << moveType))
        return LEARNSET_BIAS_STAB_WEIGHT;
    if (sLearnsetBiasInfo.partialStabTypes & (1u << moveType))
        return LEARNSET_BIAS_PARTIAL_STAB_WEIGHT;
    return 1;
}

// Picks a category, then a move that favors the Pokémon's types
static enum Move RandomizeMoveWithBias(struct Sfc32State *state, enum Species species, enum Move move)
{
    u32 start[DAMAGE_CATEGORY_STATUS + 1], end[DAMAGE_CATEGORY_STATUS + 1], weights[DAMAGE_CATEGORY_STATUS + 1];
    u32 category, total = 0, roll;
    bool32 matchLearnTime = (GetRandomizerMode(RANDOMIZER_MODE_LEARNSET) == LEARNSET_LEARN_TIME);
    enum Move result = move;

    if (move == MOVE_NONE || move >= MOVES_COUNT)
        return move;

    if (!sLearnTimeMovePools.initialized)
        BuildLearnTimeMovePools();

    UpdateLearnsetBiasInfo(species);
    for (category = 0; category <= DAMAGE_CATEGORY_STATUS; category++)
    {
        if (matchLearnTime)
        {
            GetLearnTimePoolRange(category, GetMoveLearnTime(move), &start[category], &end[category]);
        }
        else
        {
            // All of this category's learnTime pools
            start[category] = sLearnTimeMovePools.poolStart[GetLearnTimePoolId(category, 0)];
            end[category] = sLearnTimeMovePools.poolStart[GetLearnTimePoolId(category + 1, 0)];
        }

        // Without stat weights: LEARN_TIME keeps the category, RANDOM weights by pool size
        if (sLearnsetBiasInfo.hasStatWeights)
            weights[category] = sLearnsetBiasInfo.categoryWeights[category];
        else
            weights[category] = matchLearnTime ? (category == GetMoveCategory(move)) : end[category] - start[category];
        // Empty pools (e.g., no damaging LEARN_UNIVERSAL moves)
        if (start[category] == end[category])
            weights[category] = 0;
        total += weights[category];
    }
    if (total == 0)
        return move;

    roll = RandomizerNextRange(state, total);
    for (category = 0; roll >= weights[category]; category++)
        roll -= weights[category];

    // Keeps a move with a chance of (type weight / LEARNSET_BIAS_STAB_WEIGHT)
    for (u32 tries = 0; tries < LEARNSET_BIAS_MAX_TRIES; tries++)
    {
        roll = RandomizerNextRange(state, (end[category] - start[category]) * LEARNSET_BIAS_STAB_WEIGHT);
        result = sLearnTimeMovePools.moves[start[category] + roll / LEARNSET_BIAS_STAB_WEIGHT];
        if (roll % LEARNSET_BIAS_STAB_WEIGHT < GetTypeBiasWeight(GetMoveType(result)))
            break;
    }
    return result;
}

enum Move RandomizeMove(enum Species species, enum Move move, u16 level) {
    if (!IsRandomizerFeatureEnabled(RANDOMIZER_FEATURE_LEARNSET))
        return move;
    // Prism Break only works for Necrozma
    if (move == MOVE_PRISM_BREAK)
        return move;

    // We need to create a very stable seed that will always
    // return the same thing for the same pokemon at the same level
    const u8 minIndex = 1;
    struct Sfc32State state = RandomizerRandSeed(RANDOMIZER_REASON_LEARNSET, species, ((u32) move << 16) | (u32) level);

    if (GetRandomizerMode(RANDOMIZER_MODE_LEARNSET_BIAS))
        return RandomizeMoveWithBias(&state, species, move);
    if (GetRandomizerMode(RANDOMIZER_MODE_LEARNSET) == LEARNSET_LEARN_TIME)
        return RandomizeMoveByLearnTime(&state, move);

    enum Move randomizedMove = RandomizerNextRange(&state, MOVES_COUNT - minIndex) + minIndex;
    u8 i = 0;
    while (!isMoveAllowed(randomizedMove)){
        state = RandomizerRandSeed(RANDOMIZER_REASON_LEARNSET, ((u32) ++i << 24) | (u32) species, ((u32) move << 16) | (u32) level);
        randomizedMove = RandomizerNextRange(&state, MOVES_COUNT - minIndex) + minIndex;
    }
    return randomizedMove;
}

bool32 IsLegendaryAbility(enum Ability ability)
{
    for (u32 i = 0; i < ARRAY_COUNT(RandomizerLegendaryAbilities); i++)
    {
        if (ability == RandomizerLegendaryAbilities[i])
            return TRUE;
    }
    return FALSE;
}

bool32 IsFormChangeAbility(enum Ability ability)
{
    for (u32 i = 0; i < ARRAY_COUNT(RandomizerFormeChangeAbilities); i++)
    {
        if (ability == RandomizerFormeChangeAbilities[i])
            return TRUE;
    }
    return FALSE;
}

bool8 isAbilityAllowed(enum Ability ability) {
    if (ability == ABILITY_NONE || IsLegendaryAbility(ability) || IsFormChangeAbility(ability))
        return FALSE;
    for (u32 i = 0; i < ARRAY_COUNT(RandomizerAbilitiesBans); i++){
        if (ability == RandomizerAbilitiesBans[i]){
            return FALSE;
        }
    }
    return TRUE;
}

u32 RandomizeSpeciesBaseStat(enum Species species, enum Stat stat)
{
    struct BaseStatCacheEntry *entry;
    u32 i;

    if (species == SPECIES_NONE || species >= RANDOMIZER_SPECIES_COUNT || stat >= NUM_STATS
     || !IsRandomizerFeatureEnabled(RANDOMIZER_FEATURE_BASE_STATS))
        return GetOriginalBaseStat(species, stat);

    for (i = 0; i < BASE_STAT_CACHE_SIZE; i++)
    {
        if (sRandomizedBaseStats.cache[i].species == species)
            return sRandomizedBaseStats.cache[i].stats[stat];
    }

    entry = &sRandomizedBaseStats.cache[sRandomizedBaseStats.nextCacheEntry];
    sRandomizedBaseStats.nextCacheEntry = (sRandomizedBaseStats.nextCacheEntry + 1) % BASE_STAT_CACHE_SIZE;
    entry->species = species;

    SetRandomizedBaseStats(GetSharedStatsSpecies(species), entry->stats);
    return entry->stats[stat];
}

enum Type RandomizeSpeciesType(enum Species species, u8 slot)
{
    if (species >= RANDOMIZER_SPECIES_COUNT || !IsRandomizerFeatureEnabled(RANDOMIZER_FEATURE_TYPES))
        return gSpeciesInfo[species].types[slot];
    if (!sRandomizedTypes.initialized)
        BuildRandomizedTypeTable();
    return sRandomizedTypes.types[species][slot];
}

enum Ability RandomizeAbility(enum Species species, enum Ability ability){
    if (!IsRandomizerFeatureEnabled(RANDOMIZER_FEATURE_ABILITIES))
        return ability;
    // Form-change abilities stay with their owners
    if (ability == ABILITY_NONE || IsFormChangeAbility(ability))
        return ability;
    // We need to create a very stable seed that will always
    // return the same thing for the same pokemon
    struct Sfc32State state = RandomizerRandSeed(RANDOMIZER_REASON_ABILITY, species, ability);
    // Legendary abilities only trade with each other
    if (IsLegendaryAbility(ability))
        return RandomizerLegendaryAbilities[RandomizerNextRange(&state, ARRAY_COUNT(RandomizerLegendaryAbilities))];
    enum Ability randomizedAbility = RandomizerNextRange(&state, ABILITIES_COUNT);
    u8 i = 0;
    while (!isAbilityAllowed(randomizedAbility)){
        state = RandomizerRandSeed(RANDOMIZER_REASON_ABILITY, ((u32) ++i << 24) | (u32) species, ability);
        randomizedAbility = RandomizerNextRange(&state, ABILITIES_COUNT);
    }
    return randomizedAbility;
}

bool8 IsTrainerRandomized(const struct Trainer* trainer){
    for (u32 i = 0; i < ARRAY_COUNT(RandomizerTrainerClassExclusions); i++){
        if (trainer->trainerClass == RandomizerTrainerClassExclusions[i]){
            return FALSE;
        }
    }
    for (u32 i = 0; i < ARRAY_COUNT(RandomizerTrainerNamesExclusions); i++){
        if (StringCompareN(trainer->trainerName, RandomizerTrainerNamesExclusions[i], TRAINER_NAME_LENGTH + 1) == 0){
            return FALSE;
        }
    }
    return TRUE;
}

static bool32 IsBallBlacklisted(enum PokeBall ball)
{
    for (u32 i = 0; i < ARRAY_COUNT(sRandomizerItemBlacklist); i++)
    {
        // ItemIdToBallId only makes sense for actual balls
        if (GetItemPocket(sRandomizerItemBlacklist[i]) == POCKET_POKE_BALLS
         && ItemIdToBallId(sRandomizerItemBlacklist[i]) == ball)
            return TRUE;
    }
    return FALSE;
}

static bool32 IsBallUsedByTrainerClass(enum PokeBall ball)
{
    for (u32 i = 0; i < TRAINER_CLASS_COUNT; i++)
    {
        if (gTrainerClasses[i].ball == ball)
            return TRUE;
    }
    return FALSE;
}

// Balls set by trainer-class can bypass the item blacklist
static bool32 IsBallAllowedForTrainerMon(enum PokeBall ball)
{
    return !IsBallBlacklisted(ball) || IsBallUsedByTrainerClass(ball);
}

struct TrainerMon RandomizeTrainerMon(const struct Trainer* trainer, u8 monsCount, u8 slot, u16 baseSeed) {
    if (!IsRandomizerFeatureEnabled(RANDOMIZER_FEATURE_TRAINER_MON))
        return trainer->party[slot];

    if (!IsTrainerRandomized(trainer)){
        return trainer->party[slot];
    }

    struct TrainerMon mon = trainer->party[slot];

    // The seed is based on the internal trainer number, the number of
    // Pokémon in that trainer's party, and which party position it is in.
    u32 seed;
    seed = (u32)baseSeed << 16;
    seed |= (u32)monsCount << 8;
    seed |= slot;

    // Randomize thrown pokeball
    // Skip BALL_STRANGE (means no ball in gTrainerClasses)
    struct Sfc32State ballState = RandomizerRandSeed(RANDOMIZER_REASON_TRAINER_PARTY, seed, mon.ball);
    do {
        mon.ball = RandomizerNextRange(&ballState, POKEBALL_COUNT - 1) + 1;
    } while (!IsBallAllowedForTrainerMon(mon.ball));

    // Randomize species
    enum Species originalSpecies = mon.species;
    mon.species = RandomizeMon(RANDOMIZER_REASON_TRAINER_PARTY, GetRandomizerMode(RANDOMIZER_MODE_SPECIES), seed, mon.species);

    if (mon.species != originalSpecies){
        // Fixed gender may not exist for the new species
        mon.gender = TRAINER_MON_RANDOM_GENDER;

        // Keep the same ability slot (e.g., hidden stays hidden)
        if (mon.ability != ABILITY_NONE){
            u32 abilitySlot;
            for (abilitySlot = 0; abilitySlot < ARRAY_COUNT(gSpeciesInfo[0].abilities); abilitySlot++){
                if (gSpeciesInfo[originalSpecies].abilities[abilitySlot] == mon.ability)
                    break;
            }
            if (abilitySlot < ARRAY_COUNT(gSpeciesInfo[0].abilities))
                mon.ability = gSpeciesInfo[mon.species].abilities[abilitySlot];
            else
                mon.ability = ABILITY_NONE;
        }
    }

    // Randomize moveset
    // First, create an initial moveset as if it was a wild pokemon
    // This will benefit from the move randomization feature for that species
    // if this feature is enabled, else, it'll pick from that speice's moveset
    // We create a fake temporary boxMon to get moves from because a TrainerMon don't have a BoxPokemon
    struct BoxPokemon boxMon;

    CreateBoxMon(&boxMon, mon.species, mon.lvl, 0, OTID_STRUCT_PLAYER_ID);

    GiveBoxMonInitialMoveset(&boxMon);

    for (u8 i = 0; i < MAX_MON_MOVES; i++){
        if (mon.moves[i] != MOVE_NONE){
            mon.moves[i] = GetBoxMonData(&boxMon, MON_DATA_MOVE1 + i);
        }
    }
    return mon;
}

enum Species RandomizeStaticEncounterMon(enum Species species, u8 mapNum, u8 mapGroup, u8 localId) {
    if (!IsRandomizerFeatureEnabled(RANDOMIZER_FEATURE_STATIC_MON))
        return species;

    // The seed is based on the location of the object event.
    u32 seed;
    seed = (u32)mapNum << 16;
    seed |= (u32)mapGroup << 8;
    seed |= localId;

    return RandomizeMon(RANDOMIZER_REASON_STATIC_ENCOUNTER, GetRandomizerMode(RANDOMIZER_MODE_SPECIES), seed, species);

}

// Finds the final stage with the highest BST
// Call on enabled species only
static void GetStrongestEvolution(enum Species species, u32 stage, struct StarterCandidate *candidate)
{
    const struct Evolution *evolutions = GetSpeciesEvolutions(species);
    bool32 canEvolve = FALSE;

    for (u32 i = 0; stage + 1 < RANDOMIZER_MAX_EVO_STAGES && evolutions != NULL && evolutions[i].method != EVOLUTIONS_END; i++)
    {
        enum Species target = evolutions[i].targetSpecies;
        if (target >= RANDOMIZER_SPECIES_COUNT || target == species || !IsSpeciesEnabled(target))
            continue;
        canEvolve = TRUE;
        GetStrongestEvolution(target, stage + 1, candidate);
    }
    if (!canEvolve)
    {
        if (candidate->strongestEvo == SPECIES_NONE || GetOriginalBaseStatTotal(species) > GetOriginalBaseStatTotal(candidate->strongestEvo))
            candidate->strongestEvo = species;
        candidate->evoStages = max(candidate->evoStages, stage + 1);
    }
}

struct StarterCandidate GetStarterCandidate(enum Species species)
{
    struct StarterCandidate candidate = {.species = species};
    GetStrongestEvolution(species, 0, &candidate);
    return candidate;
}

// Pass NULL candidates to only count
static u32 GetStarterCandidates(const u32 *hasPreEvolution, struct StarterCandidate *candidates)
{
    u32 count = 0;

    for (u32 species = SPECIES_NONE + 1; species < RANDOMIZER_SPECIES_COUNT; species++)
    {
        if (!IsSpeciesPermitted(species) || HasPreEvolution(hasPreEvolution, species))
            continue;
        if (candidates != NULL)
            candidates[count] = GetStarterCandidate(species);
        count++;
    }
    return count;
}

struct StarterRules
{
    const struct SpeciesTable *table; // For STARTER_TIER_MATCH
    u16 minGroup;
    u16 maxGroup;
    enum BattleFrontierTiers forcedTier; // Used unless matching
    bool8 matching;
    bool8 threeStage;
    bool8 allowSingleStage;
};

static bool32 IsStarterCandidateAllowed(const struct StarterCandidate *candidate, const struct StarterRules *rules, const u16 *chosen, u32 chosenCount)
{
    for (u32 i = 0; i < chosenCount; i++)
    {
        if (chosen[i] == candidate->species)
            return FALSE;
    }
    if (candidate->evoStages < 2 && !rules->allowSingleStage)
        return FALSE;
    if (candidate->evoStages < 3 && rules->threeStage)
        return FALSE;
    if (rules->matching)
    {
        u16 group = GetSpeciesGroup(rules->table, candidate->strongestEvo);
        return group != GROUP_INVALID && group >= rules->minGroup && group <= rules->maxGroup;
    }
    return gSpeciesInfo[candidate->strongestEvo].monTier == rules->forcedTier;
}

static const enum BattleFrontierTiers sStarterForcedTiers[STARTER_TIER_COUNT] =
{
    [STARTER_TIER_MUNDANE]   = MUNDANE_TIER,
    [STARTER_TIER_EXOTIC]    = EXOTIC_TIER,
    [STARTER_TIER_PRESTIGE]  = PRESTIGE_TIER,
    [STARTER_TIER_REGAL]     = REGAL_TIER,
    [STARTER_TIER_MYTHICAL]  = MYTHICAL_TIER,
    [STARTER_TIER_LEGENDARY] = LEGENDARY_TIER,
    [STARTER_TIER_DIVINE]    = DIVINE_TIER,
};

// If a slot has no picks: drop 3 stages, then evolving, then keep the original starter
static void RandomizeStarters(const u16 *originalStarters, u32 starterHash)
{
    u32 hasPreEvolution[SPECIES_BITS_SIZE] = {0};
    struct Sfc32State state = RandomizerRandSeed(RANDOMIZER_REASON_STARTER, starterHash, 0);
    enum RandomizerSpeciesMode mode = GetRandomizerMode(RANDOMIZER_MODE_SPECIES);
    enum RandomizerStarterTier tierChoice = GetRandomizerMode(RANDOMIZER_MODE_STARTER_TIER);
    struct StarterCandidate *candidates;
    u32 candidateCount;

    FindSpeciesWithPreEvolutions(hasPreEvolution);
    candidateCount = GetStarterCandidates(hasPreEvolution, NULL);
    candidates = Alloc(candidateCount * sizeof(*candidates));
    if (candidates == NULL)
    {
        // Out of memory, roll the starters by SPECIES MODE
        GetUniqueMonList(RANDOMIZER_REASON_STARTER, mode, starterHash, 0, RANDOMIZER_STARTER_COUNT, originalStarters, sStarterCache.starters);
        return;
    }
    GetStarterCandidates(hasPreEvolution, candidates);

    for (u32 slot = 0; slot < RANDOMIZER_STARTER_COUNT; slot++)
    {
        struct StarterRules rules = {
            .matching = (tierChoice == STARTER_TIER_MATCH),
            .forcedTier = sStarterForcedTiers[tierChoice],
            .threeStage = GetRandomizerMode(RANDOMIZER_MODE_STARTER_THREE_STAGE),
        };
        u32 step, allowed = 0;

        rules.allowSingleStage = !rules.matching && rules.forcedTier >= MYTHICAL_TIER;
        if (rules.allowSingleStage)
            rules.threeStage = FALSE;
        if (rules.matching)
        {
            struct StarterCandidate original = {.species = originalStarters[slot]};
            rules.table = GetSpeciesTable(mode);
            if (IsSpeciesEnabled(original.species))
                original = GetStarterCandidate(original.species);
            GetGroupRange(GetSpeciesGroup(rules.table, original.strongestEvo ? original.strongestEvo : original.species), mode, &rules.minGroup, &rules.maxGroup);
        }

        for (step = 0; step < 3; step++)
        {
            allowed = 0;
            for (u32 i = 0; i < candidateCount; i++)
                allowed += IsStarterCandidateAllowed(&candidates[i], &rules, sStarterCache.starters, slot);
            if (allowed > 0)
                break;
            if (step == 0)
                rules.threeStage = FALSE;
            else
                rules.allowSingleStage = TRUE;
        }

        sStarterCache.starters[slot] = originalStarters[slot];
        if (allowed > 0)
        {
            u32 pick = RandomizerNextRange(&state, allowed);
            for (u32 i = 0; i < candidateCount; i++)
            {
                if (IsStarterCandidateAllowed(&candidates[i], &rules, sStarterCache.starters, slot) && pick-- == 0)
                {
                    sStarterCache.starters[slot] = candidates[i].species;
                    break;
                }
            }
        }
    }
    Free(candidates);
}

enum Species RandomizeStarter(u16 starterSlot, const u16* originalStarters)
{
    u32 starterHash = 5381;

    if (!IsRandomizerFeatureEnabled(RANDOMIZER_FEATURE_STARTERS))
        return originalStarters[starterSlot];

    if (sStarterCache.valid && memcmp(sStarterCache.originals, originalStarters, sizeof(sStarterCache.originals)) == 0)
        return sStarterCache.starters[starterSlot];

    // Hash the starter list so that the existing starters influence the seed.
    for (u32 i = 0; i < RANDOMIZER_STARTER_COUNT; i++)
    {
        enum Species originalStarter = originalStarters[i];
        starterHash = ((starterHash << 5) + starterHash) ^ (u8)originalStarter;
        starterHash = ((starterHash << 5) + starterHash) ^ (u8)(originalStarter >> 8);
    }

    RandomizeStarters(originalStarters, starterHash);
    memcpy(sStarterCache.originals, originalStarters, sizeof(sStarterCache.originals));
    sStarterCache.valid = TRUE;
    return sStarterCache.starters[starterSlot];
}

#endif // RANDOMIZER_AVAILABLE
