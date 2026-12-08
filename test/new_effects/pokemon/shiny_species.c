#include "global.h"
#include "event_data.h"
#include "new_game.h"
#include "pokemon.h"
#include "random_mon_generation.h"
#include "test/overworld_script.h"
#include "test/test.h"

static bool32 SpeciesEvolvesInto(enum Species species, enum Species target)
{
    const struct Evolution *evolutions = GetSpeciesEvolutions(species);
    if (evolutions == NULL)
        return FALSE;

    for (u32 i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
    {
        if (evolutions[i].targetSpecies == target)
            return TRUE;
    }
    return FALSE;
}

TEST("(Shiny Species) A pre-evolution has a .shinySpecies that evolves into its evolution's .shinySpecies")
{
    enum Species species = SPECIES_NONE;

    for (enum Species i = SPECIES_NONE; i < NUM_SPECIES; i++)
    {
        if (IsSpeciesEnabled(i) && gSpeciesInfo[i].shinySpecies != SPECIES_NONE)
            PARAMETRIZE_LABEL("ID:%d - %S", i, gSpeciesInfo[i].speciesName) { species = i; }
    }

    enum Species preEvolution = GetSpeciesPreEvolution(species);
    if (preEvolution != SPECIES_NONE)
    {
        EXPECT_NE(gSpeciesInfo[preEvolution].shinySpecies, SPECIES_NONE);
        EXPECT(SpeciesEvolvesInto(gSpeciesInfo[preEvolution].shinySpecies, gSpeciesInfo[species].shinySpecies));
    }
}

TEST("(Shiny Species) Evolutions have a .shinySpecies whenever their pre-evolution's .shinySpecies can evolve")
{
    enum Species species = SPECIES_NONE;
    enum Species missing = SPECIES_NONE;

    for (enum Species i = SPECIES_NONE; i < NUM_SPECIES; i++)
    {
        if (IsSpeciesEnabled(i) && gSpeciesInfo[i].shinySpecies != SPECIES_NONE)
            PARAMETRIZE_LABEL("ID:%d - %S", i, gSpeciesInfo[i].speciesName) { species = i; }
    }

    const struct Evolution *evolutions = GetSpeciesEvolutions(species);
    const struct Evolution *shinyEvolutions = GetSpeciesEvolutions(gSpeciesInfo[species].shinySpecies);
    if (evolutions != NULL && shinyEvolutions != NULL && shinyEvolutions[0].method != EVOLUTIONS_END)
    {
        for (u32 i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
        {
            enum Species target = evolutions[i].targetSpecies;
            if (IsSpeciesEnabled(target) && gSpeciesInfo[target].shinySpecies == SPECIES_NONE)
                missing = target;
        }
    }
    EXPECT_EQ(missing, SPECIES_NONE);
}

TEST("(Shiny Species) A shiny roll keeps its species and shiny colors while P_FLAG_SHINY_SPECIES is clear")
{
    struct Pokemon mon;

    ASSUME(gSpeciesInfo[SPECIES_ZIGZAGOON].shinySpecies == SPECIES_ZIGZAGOON_GALAR);
    SetTrainerId(0, gSaveBlock2Ptr->playerTrainerId);
    CreateMon(&mon, SPECIES_ZIGZAGOON, 5, 0, OTID_STRUCT_PLAYER_ID);

    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), SPECIES_ZIGZAGOON);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_IS_SHINY), TRUE);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_IS_SHINY_SPECIES), FALSE);
}

TEST("(Shiny Species) A shiny roll becomes its .shinySpecies with standard colors while P_FLAG_SHINY_SPECIES is set")
{
    struct Pokemon mon;

    ASSUME(gSpeciesInfo[SPECIES_ZIGZAGOON].shinySpecies == SPECIES_ZIGZAGOON_GALAR);
    FlagSet(P_FLAG_SHINY_SPECIES);
    SetTrainerId(0, gSaveBlock2Ptr->playerTrainerId);
    CreateMon(&mon, SPECIES_ZIGZAGOON, 5, 0, OTID_STRUCT_PLAYER_ID);

    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), SPECIES_ZIGZAGOON_GALAR);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_IS_SHINY), FALSE);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_IS_SHINY_SPECIES), TRUE);
}

TEST("(Shiny Species) A non-shiny roll keeps its species while P_FLAG_SHINY_SPECIES is set")
{
    struct Pokemon mon;

    ASSUME(gSpeciesInfo[SPECIES_ZIGZAGOON].shinySpecies == SPECIES_ZIGZAGOON_GALAR);
    FlagSet(P_FLAG_SHINY_SPECIES);
    SetTrainerId(0, gSaveBlock2Ptr->playerTrainerId);
    CreateMon(&mon, SPECIES_ZIGZAGOON, 5, SHINY_ODDS, OTID_STRUCT_PLAYER_ID);

    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), SPECIES_ZIGZAGOON);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_IS_SHINY), FALSE);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_IS_SHINY_SPECIES), FALSE);
}

TEST("(Shiny Species) Mons with a preset OT stay shiny instead of becoming their .shinySpecies")
{
    struct Pokemon mon;

    ASSUME(gSpeciesInfo[SPECIES_ZIGZAGOON].shinySpecies == SPECIES_ZIGZAGOON_GALAR);
    FlagSet(P_FLAG_SHINY_SPECIES);
    CreateMon(&mon, SPECIES_ZIGZAGOON, 5, 0, OTID_STRUCT_PRESET(0));

    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), SPECIES_ZIGZAGOON);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_IS_SHINY), TRUE);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_IS_SHINY_SPECIES), FALSE);
}

TEST("(Shiny Species) givemon gives a swapped mon the moves of its .shinySpecies")
{
    static const u16 defaultMoves[MAX_MON_MOVES] = {MOVE_DEFAULT, MOVE_DEFAULT, MOVE_DEFAULT, MOVE_DEFAULT};
    enum Move baseMoves[MAX_MON_MOVES];
    enum Move shinyMoves[MAX_MON_MOVES];
    bool32 movesDiffer = FALSE;

    ASSUME(gSpeciesInfo[SPECIES_ZIGZAGOON].shinySpecies == SPECIES_ZIGZAGOON_GALAR);
    ResolveMoves(SPECIES_ZIGZAGOON, 30, defaultMoves, baseMoves);
    ResolveMoves(SPECIES_ZIGZAGOON_GALAR, 30, defaultMoves, shinyMoves);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        if (baseMoves[i] != shinyMoves[i])
            movesDiffer = TRUE;
    }
    ASSUME(movesDiffer);

    FlagSet(P_FLAG_SHINY_SPECIES);
    FlagSet(P_FLAG_FORCE_SHINY);
    ZeroPlayerPartyMons();
    RUN_OVERWORLD_SCRIPT(
        givemon SPECIES_ZIGZAGOON, 30;
    );

    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_ZIGZAGOON_GALAR);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE1 + i), shinyMoves[i]);
}

TEST("(Shiny Species) givemon's shinyMode decides the swap instead of the shiny roll")
{
    u32 shinyMode;
    enum Species expectedSpecies;

    PARAMETRIZE { shinyMode = SHINY_MODE_ALWAYS; expectedSpecies = SPECIES_ZIGZAGOON_GALAR; }
    PARAMETRIZE { shinyMode = SHINY_MODE_NEVER;  expectedSpecies = SPECIES_ZIGZAGOON; }

    ASSUME(gSpeciesInfo[SPECIES_ZIGZAGOON].shinySpecies == SPECIES_ZIGZAGOON_GALAR);
    FlagSet(P_FLAG_SHINY_SPECIES);
    FlagSet(P_FLAG_FORCE_SHINY);
    ZeroPlayerPartyMons();
    VarSet(VAR_TEMP_0, shinyMode);
    RUN_OVERWORLD_SCRIPT(
        givemon SPECIES_ZIGZAGOON, 5, shinyMode=VAR_TEMP_0;
    );

    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), expectedSpecies);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_IS_SHINY), FALSE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_IS_SHINY_SPECIES), shinyMode == SHINY_MODE_ALWAYS);
}
