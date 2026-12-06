#include "global.h"
#include "pokemon.h"
#include "randomizer.h"
#include "test/test.h"

#if RANDOMIZER_AVAILABLE == TRUE

enum
{
    STAGE_NO_EVO = 0xFE,
    STAGE_LEGENDARY = 0xFF,
};

static bool32 HasEvolutions(enum Species species)
{
    const struct Evolution *evolutions = GetSpeciesEvolutions(species);
    return evolutions != NULL && evolutions[0].method != EVOLUTIONS_END;
}

// Cleffa, Igglybuff and Budew don't count as a stage
static u32 GetEvolutionStage(enum Species form)
{
    u32 stage = 0;
    enum Species preEvolution, species = GET_BASE_SPECIES_ID(form);

    if (IsSpeciesLegendaryAny(species))
        return STAGE_LEGENDARY;

    while ((preEvolution = GetSpeciesPreEvolution(species)) != SPECIES_NONE)
    {
        if (preEvolution != SPECIES_CLEFFA && preEvolution != SPECIES_IGGLYBUFF && preEvolution != SPECIES_BUDEW)
            stage++;
        species = GET_BASE_SPECIES_ID(preEvolution);
    }
    // Uses the form's own evolutions (e.g., Partner Eevee doesn't evolve)
    if (stage == 0 && !HasEvolutions(form))
        return STAGE_NO_EVO;
    return stage;
}

TEST("(Randomizer) Evolution species mode keeps a species' evolution stage")
{
    enum Species species;
    u32 stage;
    PARAMETRIZE { species = SPECIES_BULBASAUR; stage = 0; }
    PARAMETRIZE { species = SPECIES_IVYSAUR;   stage = 1; }
    PARAMETRIZE { species = SPECIES_VENUSAUR;  stage = 2; }
    PARAMETRIZE { species = SPECIES_PIKACHU;   stage = 1; } // Pichu counts as a stage
    PARAMETRIZE { species = SPECIES_RAICHU;    stage = 2; }
    PARAMETRIZE { species = SPECIES_CLEFAIRY;  stage = 0; } // Cleffa doesn't
    PARAMETRIZE { species = SPECIES_OVERQWIL;  stage = 1; }
    PARAMETRIZE { species = SPECIES_MUK_ALOLA; stage = 1; }
    PARAMETRIZE { species = SPECIES_SIRFETCHD; stage = 1; } // Galarian Farfetch'd can't be picked
    PARAMETRIZE { species = SPECIES_TAUROS;    stage = STAGE_NO_EVO; }
    PARAMETRIZE { species = SPECIES_MEWTWO;    stage = STAGE_LEGENDARY; }

    ASSUME(GetEvolutionStage(species) == stage);
    for (u32 seed = 0; seed < 16; seed++)
    {
        enum Species result = RandomizeMon(RANDOMIZER_REASON_WILD_ENCOUNTER, MON_EVOLUTION, seed, species);
        // Forms with no evolutions or pre-evolutions count as not evolving (e.g., totems, test config only)
        if (GET_BASE_SPECIES_ID(result) != result && GetSpeciesPreEvolution(result) == SPECIES_NONE && !HasEvolutions(result))
            continue;
        EXPECT_EQ(GetEvolutionStage(result), stage);
    }
}

TEST("(Randomizer) A form the randomizer can't pick is randomized as its base form")
{
    enum Species form, base;
    PARAMETRIZE { form = SPECIES_LYCANROC_MIDNIGHT;  base = SPECIES_LYCANROC_MIDDAY; }
    PARAMETRIZE { form = SPECIES_MINIOR_CORE_BLUE;   base = SPECIES_MINIOR_METEOR_RED; }
    PARAMETRIZE { form = SPECIES_OGERPON_WELLSPRING; base = SPECIES_OGERPON_TEAL; }

    for (u32 seed = 0; seed < 16; seed++)
    {
        EXPECT_EQ(RandomizeMon(RANDOMIZER_REASON_WILD_ENCOUNTER, MON_RANDOM, seed, form),
                  RandomizeMon(RANDOMIZER_REASON_WILD_ENCOUNTER, MON_RANDOM, seed, base));
    }
}

#endif // RANDOMIZER_AVAILABLE
