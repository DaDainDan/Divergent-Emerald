#ifndef GUARD_CONFIG_RANDOMIZER_H
#define GUARD_CONFIG_RANDOMIZER_H

// Global control. If FALSE, no randomizer functionality will be enabled.
#define RANDOMIZER_AVAILABLE                   TRUE

// Setting value: the player chooses this when starting a new game, and the choice is stored in that save
#define RANDOMIZER_PER_SAVE                    0xFF

#if RANDOMIZER_AVAILABLE == TRUE

// If the longest evolutionary chain (excluding babies) is longer than this,
// the dynamic evolutionary stage randomization table will be generated incorrectly.
#define RANDOMIZER_MAX_EVO_STAGES   4

#define RANDOMIZER_MAX_TM           ITEM_TM100


// The following RANDOMIZER_*_MODE variables determine standard behavior for each type of randomization.
// They can be set to a value from their respective enums, or set to RANDOMIZER_PER_SAVE to store the
// player's choice in RANDOMIZER_VAR_*_MODE from the New Game settings menu.

// Species randomization                enum RandomizerSpeciesMode
#define RANDOMIZER_MON_MODE             RANDOMIZER_PER_SAVE
#define RANDOMIZER_VAR_MON_MODE         VAR_RANDOM_MON_SETTING

// Learnset randomization               enum RandomizerLearnsetMode
#define RANDOMIZER_LEARNSET_MODE        RANDOMIZER_PER_SAVE
#define RANDOMIZER_VAR_LEARNSET_MODE    VAR_RANDOM_LEARNSET_SETTING

// Field item randomization             enum RandomizerFieldItemMode
#define RANDOMIZER_FIELD_ITEM_MODE      RANDOMIZER_PER_SAVE
#define RANDOMIZER_VAR_FIELD_ITEM_MODE  VAR_RANDOM_FIELD_ITEM_SETTING

// Type randomization                   enum RandomizerTypeMode
#define RANDOMIZER_TYPE_MODE            RANDOMIZER_PER_SAVE
#define RANDOMIZER_VAR_TYPE_MODE        VAR_RANDOM_TYPE_SETTING

// Base stat randomization              enum RandomizerBaseStatMode
#define RANDOMIZER_BASE_STAT_MODE       RANDOMIZER_PER_SAVE
#define RANDOMIZER_VAR_BASE_STAT_MODE   VAR_RANDOM_BASE_STAT_SETTING

// Base stat randomization variance     enum RandomizerBaseStatSpread
#define RANDOMIZER_BASE_STAT_SPREAD     RANDOMIZER_PER_SAVE
#define RANDOMIZER_VAR_BASE_STAT_SPREAD VAR_RANDOM_BASE_STAT_SPREAD

// Starter randomization specifications  NOTE: Randomized starters are judged by their final stage.
// STARTER_TIER (enum RandomizerStarterTier) forces starters to be a certain power tier.
// STARTER_THREE_STAGE (TRUE or FALSE) forces starters to have at least 3 stages.
#define RANDOMIZER_STARTER_TIER                 RANDOMIZER_PER_SAVE
#define RANDOMIZER_VAR_STARTER_TIER             VAR_RANDOM_STARTER_TIER
#define RANDOMIZER_STARTER_THREE_STAGE          RANDOMIZER_PER_SAVE
#define RANDOMIZER_FLAG_STARTER_THREE_STAGE     FLAG_RANDOM_STARTER_THREE_STAGE

// Wild encounter mode (TRUE or FALSE). TRUE gives each species one replacement in every wild encounter,
// with no two species sharing a replacement. FALSE rolls every encounter slot separately.
#define RANDOMIZER_WILD_ONE_TO_ONE      RANDOMIZER_PER_SAVE
#define RANDOMIZER_FLAG_WILD_ONE_TO_ONE FLAG_RANDOM_WILD_ONE_TO_ONE

// Learnset bias (TRUE or FALSE). TRUE makes randomized moves favor the Pokémon's own types, and,
// for a Pokémon whose base stats were randomized, the move category those stats suit.
#define RANDOMIZER_LEARNSET_BIAS        RANDOMIZER_PER_SAVE
#define RANDOMIZER_FLAG_LEARNSET_BIAS   FLAG_RANDOM_LEARNSET_BIAS

// Individual randomization features. Each one is:
//   TRUE or FALSE       - always enabled or disabled
//   RANDOMIZER_PER_SAVE - player selection during the intro
#define RANDOMIZE_WILD_MON      RANDOMIZER_PER_SAVE
#define RANDOMIZE_FIELD_ITEMS   RANDOMIZER_PER_SAVE
#define RANDOMIZE_TRAINER_MON   RANDOMIZER_PER_SAVE
#define RANDOMIZE_STATIC_MON    RANDOMIZER_PER_SAVE
#define RANDOMIZE_STARTERS      RANDOMIZER_PER_SAVE
#define RANDOMIZE_LEARNSET      RANDOMIZER_PER_SAVE
#define RANDOMIZE_ABILITIES     RANDOMIZER_PER_SAVE
#define RANDOMIZE_TYPES         RANDOMIZER_PER_SAVE
#define RANDOMIZE_BASE_STATS    RANDOMIZER_PER_SAVE

// New-Game choices are stored in these flags
#define RANDOMIZER_FLAG_WILD_MON        FLAG_RANDOM_WILD_MONS
#define RANDOMIZER_FLAG_FIELD_ITEMS     FLAG_RANDOM_FIELD_ITEMS
#define RANDOMIZER_FLAG_TRAINER_MON     FLAG_RANDOM_TRAINER_MONS
#define RANDOMIZER_FLAG_STATIC_MON      FLAG_RANDOM_STATIC_MONS
#define RANDOMIZER_FLAG_STARTERS        FLAG_RANDOM_STARTER_MONS
#define RANDOMIZER_FLAG_LEARNSET        FLAG_RANDOM_LEARNSETS
#define RANDOMIZER_FLAG_ABILITIES       FLAG_RANDOM_ABILITIES
#define RANDOMIZER_FLAG_TYPES           FLAG_RANDOM_TYPES
#define RANDOMIZER_FLAG_BASE_STATS      FLAG_RANDOM_BASE_STATS

// The randomizer seed. If the player enters a custom seed at new game, it's stored in these vars;
// while they're both 0, the player's trainer ID (including secret ID) is used instead.
#define RANDOMIZER_VAR_SEED_L               VAR_RANDOM_SEED_LOW_BITS
#define RANDOMIZER_VAR_SEED_H               VAR_RANDOM_SEED_HIGH_BITS

#endif // RANDOMIZER_AVAILABLE

#endif // GUARD_CONFIG_RANDOMIZER_H
