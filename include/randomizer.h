#ifndef GUARD_RANDOMIZER_H
#define GUARD_RANDOMIZER_H

#include "global.h"
#include "data.h"
#include "random.h"
#include "script.h"
#include "wild_encounter.h"
#include "config/randomizer.h"

#define RANDOMIZER_MAX_MON  (SPECIES_EGG-1)
#define RANDOMIZER_SPECIES_COUNT (RANDOMIZER_MAX_MON+1)

#define RANDOMIZER_STREAM 17

enum RandomizerFeature
{
    RANDOMIZER_FEATURE_WILD_MON,
    RANDOMIZER_FEATURE_FIELD_ITEMS,
    RANDOMIZER_FEATURE_TRAINER_MON,
    RANDOMIZER_FEATURE_STATIC_MON,
    RANDOMIZER_FEATURE_STARTERS,
    RANDOMIZER_FEATURE_LEARNSET,
    RANDOMIZER_FEATURE_ABILITIES,
    RANDOMIZER_FEATURE_TYPES,
    RANDOMIZER_FEATURE_BASE_STATS,
    RANDOMIZER_FEATURE_COUNT,
};

enum RandomizerMode
{
    RANDOMIZER_MODE_SPECIES,
    RANDOMIZER_MODE_WILD_ONE_TO_ONE,
    RANDOMIZER_MODE_STARTER_THREE_STAGE,
    RANDOMIZER_MODE_STARTER_TIER,
    RANDOMIZER_MODE_LEARNSET,
    RANDOMIZER_MODE_LEARNSET_BIAS,
    RANDOMIZER_MODE_FIELD_ITEMS,
    RANDOMIZER_MODE_TYPES,
    RANDOMIZER_MODE_BASE_STATS,
    RANDOMIZER_MODE_BASE_STAT_SPREAD,
    RANDOMIZER_MODE_COUNT,
};

enum RandomizerReason
{
    RANDOMIZER_REASON_WILD_ENCOUNTER,
    RANDOMIZER_REASON_STATIC_ENCOUNTER,
    RANDOMIZER_REASON_TRAINER_PARTY,
    RANDOMIZER_REASON_BASE_STATS,
    RANDOMIZER_REASON_SPECIES_TYPE,
    RANDOMIZER_REASON_LEARNSET,
    RANDOMIZER_REASON_FIELD_ITEM,
    RANDOMIZER_REASON_STARTER,
    RANDOMIZER_REASON_ABILITY,
    RANDOMIZER_REASON_HIDDEN_ITEM,
    RANDOMIZER_REASON_WILD_SWAP,
};

enum RandomizerSpeciesMode {
    // Any valid species can be randomized to any other valid species.
    MON_RANDOM,
    // Swaps with Pokemon that share the same power tier.
    MON_RANDOM_TIER,
    // Same as MON_RANDOM, but legends are only replaced with other legends
    MON_RANDOM_LEGEND_AWARE,
    // Randomized Pokemon share similar base stats to the original Pokemon
    MON_RANDOM_BST,
    // Randomized Pokemon will be at the same evolution stage as the original Pokemon
    MON_EVOLUTION,
    // Other modes here.
    MON_MODE_COUNT
};

enum RandomizerLearnsetMode {
    // Any allowed move can be randomized to any other allowed move.
    LEARNSET_RANDOM,
    // Moves are randomized to moves with the same category and learnTime.
    LEARNSET_LEARN_TIME,
    // Other modes here.
    LEARNSET_MODE_COUNT
};

enum RandomizerFieldItemMode {
    // Any whitelisted item can be randomized to any other whitelisted item.
    FIELD_ITEMS_RANDOM,
    // Items are randomized to items in the same pool (see data/randomizer/item_pools.h).
    FIELD_ITEMS_GROUPED,
    // Other modes here.
    FIELD_ITEM_MODE_COUNT
};

enum RandomizerTypeMode {
    // Each species (with its forms) gets its own type-for-type swap, separate from its evolutions.
    TYPES_PER_SPECIES,
    // Each evolution family (with all its forms) gets its own type-for-type swap.
    TYPES_PER_FAMILY,
    // Other modes here.
    TYPE_MODE_COUNT
};

enum RandomizerBaseStatMode {
    // Each species rolls a unique stat spread.
    BASE_STATS_PER_SPECIES,
    // Each evolution family shares the same stat spread, applied to each member's own BST.
    BASE_STATS_PER_FAMILY,
    // Other modes here.
    BASE_STAT_MODE_COUNT
};

// In FIELD_ITEMS_GROUPED mode, a found item only rolls into whitelisted items from its own pool.
enum __attribute__((packed)) FieldItemPool
{
    FIELD_ITEM_POOL_NONE,
    FIELD_ITEM_POOL_PREMIUM,
    FIELD_ITEM_POOL_FIELD_USE,
    FIELD_ITEM_POOL_RECOVERY,
    FIELD_ITEM_POOL_STAT_BOOST,
    FIELD_ITEM_POOL_LEVEL_UP,
    FIELD_ITEM_POOL_FLUTE,
    FIELD_ITEM_POOL_FOSSIL,
    FIELD_ITEM_POOL_EVOLUTION,
    FIELD_ITEM_POOL_SPECIAL_HELD,
    FIELD_ITEM_POOL_HELD,
    FIELD_ITEM_POOL_TRAINING_HELD,
    FIELD_ITEM_POOL_VALUABLE,
    FIELD_ITEM_POOL_POKE_BALL,
    FIELD_ITEM_POOL_BERRY,
};

// How randomized base stats are arranged: SHUFFLE reorders each species' own stats, and the rest
// spread its total from flattest to spikiest (see data/randomizer/base_stat_limits.h)
enum RandomizerBaseStatSpread {
    BASE_STAT_SPREAD_SHUFFLE,
    BASE_STAT_SPREAD_EVEN,
    BASE_STAT_SPREAD_NATURAL,
    BASE_STAT_SPREAD_VARIED,
    BASE_STAT_SPREAD_SPIKY,
    BASE_STAT_SPREAD_EXTREME,
    BASE_STAT_SPREAD_COUNT
};

// MATCH judges each starter's family by SPECIES MODE; the rest force its final stage's tier
enum RandomizerStarterTier {
    STARTER_TIER_MATCH,
    STARTER_TIER_MUNDANE,
    STARTER_TIER_EXOTIC,
    STARTER_TIER_PRESTIGE,
    STARTER_TIER_REGAL,
    STARTER_TIER_MYTHICAL,
    STARTER_TIER_LEGENDARY,
    STARTER_TIER_DIVINE,
    STARTER_TIER_COUNT
};

// This struct holds randomizer choice data before they are written to the save file.
struct RandomizerSettings
{
    u16 features; // One bit per enum RandomizerFeature
    u8 modes[RANDOMIZER_MODE_COUNT];
    u32 seed; // uses the player's trainer ID if unset
};

// Starter are judged based on their final evolution, and how many evolutions they have.
struct StarterCandidate
{
    enum Species species;
    enum Species strongestEvo;
    u8 evoStages;
};

extern struct RandomizerSettings gRandomizerNewGameSettings;

void ResetRandomizerNewGameSettings(void);
void ApplyRandomizerNewGameSettings(void);
bool32 IsRandomizerFeatureEnabled(enum RandomizerFeature feature);
u32 GetRandomizerMode(enum RandomizerMode mode);
u32 GetRandomizerModeCount(enum RandomizerMode mode);
// Config value: TRUE/FALSE or a mode, or RANDOMIZER_PER_SAVE
u32 GetRandomizerFeatureSetting(enum RandomizerFeature feature);
u32 GetRandomizerModeSetting(enum RandomizerMode mode);

// Items
enum Item RandomizeFoundItem(enum Item itemId, u8 mapNum, u8 mapGroup, u8 localId);
void FindItemRandomize_NativeCall(struct ScriptContext *ctx);
void FindHiddenItemRandomize_NativeCall(struct ScriptContext *ctx);
enum FieldItemPool GetFieldItemPool(enum Item itemId);
// Encounters
enum Species RandomizeWildEncounter(enum Species species, u8 mapNum, u8 mapGroup, enum WildPokemonArea area, u8 slot);
enum Species RandomizeStaticEncounterMon(enum Species species, u8 mapNum, u8 mapGroup, u8 localId);
enum Species RandomizeStarter(u16 starterSlot, const u16* originalStarters);
struct StarterCandidate GetStarterCandidate(enum Species species);

// Once the randomizer is set up, in RAM mode, you can call this to preload the tables.
// This avoids a short hitch the first time the randomizer is used.
// It's also a good idea to call this function if the randomizer mode changes.
void PreloadRandomizationTables(void);

enum Species RandomizeMon(enum RandomizerReason reason, enum RandomizerSpeciesMode mode, u32 seed, enum Species species);
bool32 IsSpeciesPermitted(enum Species species);
enum Move RandomizeMove(enum Species species, enum Move move, u16 level);
struct TrainerMon RandomizeTrainerMon(const struct Trainer* trainer, u8 monsCount, u8 slot, u16 baseSeed);
enum Ability RandomizeAbility(enum Species species, enum Ability ability);
enum Type RandomizeSpeciesType(enum Species species, u8 slot);
enum Type GetRandomizerTypeGroup(enum Type type);
bool32 IsTypeRandomizerBanned(enum Species species);
u32 RandomizeSpeciesBaseStat(enum Species species, enum Stat stat);
u32 GetOriginalBaseStat(enum Species species, enum Stat stat);
u32 GetOriginalBaseStatTotal(enum Species species);
bool32 HasSameOriginalBaseStats(enum Species a, enum Species b);
void GetRandomizerBaseStatLimits(u32 total, u32 *floors, u32 *caps);

#endif // GUARD_RANDOMIZER_H