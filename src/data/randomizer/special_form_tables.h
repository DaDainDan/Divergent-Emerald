#include "global.h"
#include "constants/species.h"



const enum Species sPaldeanTaurosFormChoices[] = {
    SPECIES_TAUROS_PALDEA_AQUA,
    SPECIES_TAUROS_PALDEA_BLAZE,
    SPECIES_TAUROS_PALDEA_COMBAT,
};

const enum Species sFloetteFormChoices[] = {
    SPECIES_FLOETTE_BLUE,
    SPECIES_FLOETTE_ORANGE,
    SPECIES_FLOETTE_RED,
    SPECIES_FLOETTE_WHITE,
    SPECIES_FLOETTE_YELLOW,
};

const enum Species sBasculinFormChoices[] = {
    SPECIES_BASCULIN_RED_STRIPED,
    SPECIES_BASCULIN_BLUE_STRIPED,
};

const enum Species sMiniorFormChoices[] = {
    SPECIES_MINIOR_METEOR_RED,
    SPECIES_MINIOR_METEOR_ORANGE,
    SPECIES_MINIOR_METEOR_YELLOW,
    SPECIES_MINIOR_METEOR_GREEN,
    SPECIES_MINIOR_METEOR_BLUE,
    SPECIES_MINIOR_METEOR_INDIGO,
    SPECIES_MINIOR_METEOR_VIOLET,
};

const enum Species sDarmanitanFormChoices[] = {
    SPECIES_DARMANITAN_STANDARD,
    SPECIES_DARMANITAN_ZEN,
};

const enum Species sMeowsticFormChoices[] = {
    SPECIES_MEOWSTIC_M,
    SPECIES_MEOWSTIC_F,
};

const enum Species sToxtricityFormChoices[] = {
    SPECIES_TOXTRICITY_AMPED,
    SPECIES_TOXTRICITY_LOW_KEY,
};

const enum Species sUrshifuFormChoices[] = {
    SPECIES_URSHIFU_SINGLE_STRIKE,
    SPECIES_URSHIFU_RAPID_STRIKE,
};

const enum Species sTatsugiriFormChoices[] = {
    SPECIES_TATSUGIRI_CURLY,
    SPECIES_TATSUGIRI_DROOPY,
    SPECIES_TATSUGIRI_STRETCHY,
};

struct RandomizerRareFormInfo {
    enum Species commonForm;
    enum Species rareForm;
    u32 inverseRareFormChance;
};

const struct RandomizerRareFormInfo sMausholdRareFormInfo =
{
    .commonForm = SPECIES_MAUSHOLD_FOUR,
    .rareForm = SPECIES_MAUSHOLD_THREE,
    .inverseRareFormChance = 100
};

const struct RandomizerRareFormInfo sSinisteaRareFormInfo =
{
    .commonForm = SPECIES_SINISTEA_PHONY,
    .rareForm = SPECIES_SINISTEA_ANTIQUE,
    .inverseRareFormChance = 100
};

const struct RandomizerRareFormInfo sPoltchageistRareFormInfo =
{
    .commonForm = SPECIES_POLTCHAGEIST_COUNTERFEIT,
    .rareForm = SPECIES_POLTCHAGEIST_ARTISAN,
    .inverseRareFormChance = 100
};

const struct RandomizerRareFormInfo sSinistchaRareFormInfo =
{
    .commonForm = SPECIES_SINISTCHA_UNREMARKABLE,
    .rareForm = SPECIES_SINISTCHA_MASTERPIECE,
    .inverseRareFormChance = 100
};

const struct RandomizerRareFormInfo sPolteageistRareFormInfo =
{
    .commonForm = SPECIES_POLTEAGEIST_PHONY,
    .rareForm = SPECIES_POLTEAGEIST_ANTIQUE,
    .inverseRareFormChance = 100
};

const struct RandomizerRareFormInfo sDudunsparceRareFormInfo =
{
    .commonForm = SPECIES_DUDUNSPARCE_TWO_SEGMENT,
    .rareForm = SPECIES_DUDUNSPARCE_THREE_SEGMENT,
    .inverseRareFormChance = 100
};