#include "constants/pokemon.h"
#include "constants/species.h"

// Relative chance of each type being rolled by the type randomizer. 0 means it's never rolled,
// and a species with that type keeps its vanilla types.
// Pre-filled from how many enabled species had each type.
static const u16 sRandomizerTypeWeights[NUMBER_OF_MON_TYPES] =
{
    [TYPE_NORMAL]   = 157,
    [TYPE_FIGHTING] = 72,
    [TYPE_FLYING]   = 70,
    [TYPE_POISON]   = 77,
    [TYPE_GROUND]   = 42,
    [TYPE_ROCK]     = 70,
    [TYPE_BUG]      = 84,
    [TYPE_GHOST]    = 31,
    [TYPE_STEEL]    = 71,
    [TYPE_FIRE]     = 33,
    [TYPE_WATER]    = 77,
    [TYPE_GRASS]    = 110,
    [TYPE_ELECTRIC] = 55,
    [TYPE_PSYCHIC]  = 92,
    [TYPE_ICE]      = 27,
    [TYPE_DRAGON]   = 99,
    [TYPE_DARK]     = 93,
    [TYPE_FAIRY]    = 145,
    [TYPE_TERRA]    = 34,
    [TYPE_FROST]    = 29,
    [TYPE_OCEAN]    = 65,
    [TYPE_FLAME]    = 49,
    [TYPE_UNDEAD]   = 34,
    [TYPE_WIND]     = 8,
    [TYPE_MUD]      = 11,
    [TYPE_SAND]     = 2,
};

static const u16 sRandomizerTypeWeightsEven[NUMBER_OF_MON_TYPES] =
{
    [TYPE_NORMAL]   = 100,
    [TYPE_FIGHTING] = 100,
    [TYPE_FLYING]   = 75,
    [TYPE_POISON]   = 100,
    [TYPE_GROUND]   = 25,
    [TYPE_ROCK]     = 100,
    [TYPE_BUG]      = 100,
    [TYPE_GHOST]    = 50,
    [TYPE_STEEL]    = 100,
    [TYPE_FIRE]     = 50,
    [TYPE_WATER]    = 50,
    [TYPE_GRASS]    = 100,
    [TYPE_ELECTRIC] = 100,
    [TYPE_PSYCHIC]  = 100,
    [TYPE_ICE]      = 50,
    [TYPE_DRAGON]   = 100,
    [TYPE_DARK]     = 100,
    [TYPE_FAIRY]    = 100,
    [TYPE_TERRA]    = 25,
    [TYPE_FROST]    = 50,
    [TYPE_OCEAN]    = 50,
    [TYPE_FLAME]    = 50,
    [TYPE_UNDEAD]   = 50,
    [TYPE_WIND]     = 25,
    [TYPE_MUD]      = 25,
    [TYPE_SAND]     = 25,
};

// Alt versions of a standard type. A randomized species never gets two types from the same group.
// Types not listed are their own group.
static const enum Type sRandomizerTypeGroups[NUMBER_OF_MON_TYPES] =
{
    [TYPE_FLAME]  = TYPE_FIRE,
    [TYPE_OCEAN]  = TYPE_WATER,
    [TYPE_FROST]  = TYPE_ICE,
    [TYPE_UNDEAD] = TYPE_GHOST,
    [TYPE_WIND]   = TYPE_FLYING,
    [TYPE_TERRA]  = TYPE_GROUND,
    [TYPE_MUD]    = TYPE_GROUND,
    [TYPE_SAND]   = TYPE_GROUND,
};

// These species (and all their forms) get their types from a mechanic, so they keep vanilla types.
static const enum Species sTypeRandomizerExcludedSpecies[] =
{
    SPECIES_CASTFORM,
    SPECIES_ARCEUS,
    SPECIES_SILVALLY,
};
