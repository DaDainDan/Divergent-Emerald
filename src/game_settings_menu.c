#include "global.h"
#include "game_settings_menu.h"
#include "bg.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "list_menu.h"
#include "main.h"
#include "main_menu.h"
#include "malloc.h"
#include "menu.h"
#include "palette.h"
#include "randomizer.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "constants/characters.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// New game settings, shown between NEW GAME and the intro once customizationUnlocked is set

enum
{
    PAGE_MAIN,
#if RANDOMIZER_AVAILABLE == TRUE
    PAGE_RANDOMIZER,
    PAGE_RANDOMIZER_MODES,
#endif
    PAGE_COUNT,
};

enum
{
    ROW_START_GAME,             // Leaves the screen and starts the intro
    ROW_PAGE,                   // Opens another page (param: page)
    ROW_FORCED_SHINY,           // On/off
#if RANDOMIZER_AVAILABLE == TRUE
    ROW_RANDOMIZER_FEATURE,     // On/off (param: enum RandomizerFeature)
    ROW_RANDOMIZER_MODE,        // Param: enum RandomizerMode
    ROW_SEED,
#endif
};

struct SettingsRow
{
    u8 type;
    u8 param;
    const u8 *label;
    const u8 *description; // NULL if the description depends on the row's value
};

struct SettingsPage
{
    const u8 *title;
    const struct SettingsRow *rows;
    u8 rowCount;
    u8 parent; // The page B goes back to
};

enum
{
    WIN_TITLE,
    WIN_LIST,
    WIN_HELP,
};

#define TEXT_PALETTE        1  // Option menu text palette (title and list)
#define STD_PALETTE         2  // Standard menu palette (help line and keypad icons)
#define FRAME_PALETTE       7
#define FRAME_TILE_BASE     0x1C0
#define LIST_LEFT           2
#define LIST_TOP            3
#define LIST_WIDTH          26
#define VISIBLE_ROWS        6
#define ROW_HEIGHT          16
#define HELP_TOP            17
#define TITLE_WIDTH         28
#define SEED_DIGITS         8
#define TAG_SCROLL_ARROW    0x1100

struct GameSettingsMenu
{
    u8 page;
    u8 cursor;
    u16 scroll; // Read directly by the scroll arrows
    u8 returnCursors[PAGE_COUNT]; // Cursor to restore when backing out of a sub-page
    u8 scrollArrowTaskId;
    bool8 editingSeed;
    u8 seedDigit;
    u32 seedBackup;
};

static void Task_GameSettingsFadeIn(u8 taskId);
static void Task_GameSettingsHandleInput(u8 taskId);
static void Task_GameSettingsFadeOut(u8 taskId);
static void OpenPage(u8 page, u8 cursor);
static void DrawPage(void);

static EWRAM_DATA struct GameSettingsMenu *sMenu = NULL;

static const u16 sBgColor[] = {RGB_BLACK};
static const u16 sTextPal[] = INCGFX_U16("graphics/interface/option_menu_text.pal", ".gbapal");

// Option menu text palette colors don't match the standard TEXT_COLOR_* slots
#define OPTION_COLOR_WHITE          1
#define OPTION_COLOR_ORANGE         2
#define OPTION_COLOR_DARK_ORANGE    3
#define OPTION_COLOR_LIGHT_RED      4
#define OPTION_COLOR_RED            5
#define OPTION_COLOR_DARK_GRAY      6
#define OPTION_COLOR_LIGHT_GRAY     7

//                                    background,             foreground,                 shadow
static const u8 sTextColor_Title[]  = {TEXT_COLOR_TRANSPARENT, OPTION_COLOR_WHITE,         OPTION_COLOR_ORANGE};
static const u8 sTextColor_Label[]  = {OPTION_COLOR_WHITE,     OPTION_COLOR_ORANGE,        OPTION_COLOR_DARK_ORANGE};
static const u8 sTextColor_Value[]  = {OPTION_COLOR_WHITE,     OPTION_COLOR_DARK_GRAY,     OPTION_COLOR_LIGHT_GRAY};
static const u8 sTextColor_Locked[] = {OPTION_COLOR_WHITE,     OPTION_COLOR_LIGHT_GRAY,    OPTION_COLOR_WHITE};
static const u8 sTextColor_Help[]   = {TEXT_COLOR_WHITE,       TEXT_COLOR_DARK_GRAY,       TEXT_COLOR_LIGHT_GRAY}; // STD_PALETTE

static const u8 sText_LeftArrow[] = _("{LEFT_ARROW}");
static const u8 sText_RightArrow[] = _("{RIGHT_ARROW}");
static const u8 sText_Locked[] = _("This setting can't be changed.");
static const u8 sText_On[] = _("ON");
static const u8 sText_Off[] = _("OFF");

#if RANDOMIZER_AVAILABLE == TRUE
static const u8 sTextColor_Cursor[] = {OPTION_COLOR_WHITE, OPTION_COLOR_LIGHT_RED, OPTION_COLOR_RED};

static const u8 sText_SeedTrainerId[] = _("ID No.");
static const u8 sText_SeedEditHelp[] = _("{DPAD_UPDOWN}Digit {DPAD_LEFTRIGHT}Move {A_BUTTON}OK {B_BUTTON}Cancel");

static const u8 *const sSpeciesModeNames[MON_MODE_COUNT] =
{
    [MON_RANDOM]              = COMPOUND_STRING("ANY"),
    [MON_RANDOM_TIER]         = COMPOUND_STRING("TIER"),
    [MON_RANDOM_LEGEND_AWARE] = COMPOUND_STRING("LEGENDS"),
    [MON_RANDOM_BST]          = COMPOUND_STRING("SIMILAR BST"),
    [MON_EVOLUTION]           = COMPOUND_STRING("EVOLUTION"),
};

static const u8 *const sSpeciesModeDescriptions[MON_MODE_COUNT] =
{
    [MON_RANDOM]              = COMPOUND_STRING("Fully random species."),
    [MON_RANDOM_TIER]         = COMPOUND_STRING("Same tier rating."),
    [MON_RANDOM_LEGEND_AWARE] = COMPOUND_STRING("Legendaries stay legendary."),
    [MON_RANDOM_BST]          = COMPOUND_STRING("Similar base stat totals."),
    [MON_EVOLUTION]           = COMPOUND_STRING("Same evolution stage."),
};

static const u8 *const sWildModeNames[2] =
{
    [FALSE] = COMPOUND_STRING("PER SLOT"),
    [TRUE]  = COMPOUND_STRING("PER SPECIES"),
};

static const u8 *const sWildModeDescriptions[2] =
{
    [FALSE] = COMPOUND_STRING("Each encounter slot is random."),
    [TRUE]  = COMPOUND_STRING("Each species has one replacement."),
};

static const u8 *const sStarterStagesNames[2] =
{
    [FALSE] = COMPOUND_STRING("2+"),
    [TRUE]  = COMPOUND_STRING("3+"),
};

static const u8 *const sStarterStagesDescriptions[2] =
{
    [FALSE] = COMPOUND_STRING("Starters evolve at least once."),
    [TRUE]  = COMPOUND_STRING("Starters must have 3 or more evolutions."),
};

static const u8 *const sStarterTierNames[STARTER_TIER_COUNT] =
{
    [STARTER_TIER_MATCH]     = COMPOUND_STRING("MATCH"),
    [STARTER_TIER_MUNDANE]   = COMPOUND_STRING("MUNDANE"),
    [STARTER_TIER_EXOTIC]    = COMPOUND_STRING("EXOTIC"),
    [STARTER_TIER_PRESTIGE]  = COMPOUND_STRING("PRESTIGE"),
    [STARTER_TIER_REGAL]     = COMPOUND_STRING("REGAL"),
    [STARTER_TIER_MYTHICAL]  = COMPOUND_STRING("MYTHICAL"),
    [STARTER_TIER_LEGENDARY] = COMPOUND_STRING("LEGENDARY"),
    [STARTER_TIER_DIVINE]    = COMPOUND_STRING("DIVINE"),
};

static const u8 *const sStarterTierDescriptions[STARTER_TIER_COUNT] =
{
    [STARTER_TIER_MATCH]     = COMPOUND_STRING("Final evolutions conform to SPECIES MODE."),
    [STARTER_TIER_MUNDANE]   = COMPOUND_STRING("Final evolutions are Mundane tier."),
    [STARTER_TIER_EXOTIC]    = COMPOUND_STRING("Final evolutions are Exotic tier."),
    [STARTER_TIER_PRESTIGE]  = COMPOUND_STRING("Final evolutions are Prestige tier."),
    [STARTER_TIER_REGAL]     = COMPOUND_STRING("Final evolutions are Regal tier."),
    [STARTER_TIER_MYTHICAL]  = COMPOUND_STRING("Mythical tier. Weaker Legends."),
    [STARTER_TIER_LEGENDARY] = COMPOUND_STRING("Legendary tier. Standard Legends."),
    [STARTER_TIER_DIVINE]    = COMPOUND_STRING("Divine tier. Strongest Legends."),
};

static const u8 *const sLearnsetModeNames[LEARNSET_MODE_COUNT] =
{
    [LEARNSET_RANDOM]     = COMPOUND_STRING("ANY"),
    [LEARNSET_LEARN_TIME] = COMPOUND_STRING("MATCH"),
};

static const u8 *const sLearnsetModeDescriptions[LEARNSET_MODE_COUNT] =
{
    [LEARNSET_RANDOM]     = COMPOUND_STRING("Fully random moves."),
    [LEARNSET_LEARN_TIME] = COMPOUND_STRING("Same category and power level."),
};

static const u8 *const sLearnsetBiasNames[2] =
{
    [FALSE] = sText_Off,
    [TRUE]  = sText_On,
};

static const u8 *const sLearnsetBiasDescriptions[2] =
{
    [FALSE] = COMPOUND_STRING("Learnset ignore stats and type."),
    [TRUE]  = COMPOUND_STRING("Learnsets more often reflect stats and type."),
};

static const u8 *const sFieldItemModeNames[FIELD_ITEM_MODE_COUNT] =
{
    [FIELD_ITEMS_RANDOM]  = COMPOUND_STRING("ANY"),
    [FIELD_ITEMS_GROUPED] = COMPOUND_STRING("POOLS"),
};

static const u8 *const sFieldItemModeDescriptions[FIELD_ITEM_MODE_COUNT] =
{
    [FIELD_ITEMS_RANDOM]  = COMPOUND_STRING("Fully random items."),
    [FIELD_ITEMS_GROUPED] = COMPOUND_STRING("Similar items are pooled together."),
};

static const u8 *const sTypeModeNames[TYPE_MODE_COUNT] =
{
    [TYPES_PER_FAMILY]  = COMPOUND_STRING("FAMILY"),
    [TYPES_PER_SPECIES] = COMPOUND_STRING("SPECIES"),
};

static const u8 *const sTypeModeDescriptions[TYPE_MODE_COUNT] =
{
    [TYPES_PER_FAMILY]  = COMPOUND_STRING("Evolutions share their new types."),
    [TYPES_PER_SPECIES] = COMPOUND_STRING("Each species rolls its own types."),
};

static const u8 *const sBaseStatModeNames[BASE_STAT_MODE_COUNT] =
{
    [BASE_STATS_PER_FAMILY]  = COMPOUND_STRING("FAMILY"),
    [BASE_STATS_PER_SPECIES] = COMPOUND_STRING("SPECIES"),
};

static const u8 *const sBaseStatModeDescriptions[BASE_STAT_MODE_COUNT] =
{
    [BASE_STATS_PER_FAMILY]  = COMPOUND_STRING("Evolutions share a stat spread."),
    [BASE_STATS_PER_SPECIES] = COMPOUND_STRING("Each species has a unique stat spread."),
};

static const u8 *const sBaseStatSpreadNames[BASE_STAT_SPREAD_COUNT] =
{
    [BASE_STAT_SPREAD_SHUFFLE] = COMPOUND_STRING("SHUFFLE"),
    [BASE_STAT_SPREAD_EVEN]    = COMPOUND_STRING("EVEN"),
    [BASE_STAT_SPREAD_NATURAL] = COMPOUND_STRING("NATURAL"),
    [BASE_STAT_SPREAD_VARIED]  = COMPOUND_STRING("VARIED"),
    [BASE_STAT_SPREAD_SPIKY]   = COMPOUND_STRING("SPIKY"),
    [BASE_STAT_SPREAD_EXTREME] = COMPOUND_STRING("EXTREME"),
};

static const u8 *const sBaseStatSpreadDescriptions[BASE_STAT_SPREAD_COUNT] =
{
    [BASE_STAT_SPREAD_SHUFFLE] = COMPOUND_STRING("Same stat values, but reordered."),
    [BASE_STAT_SPREAD_EVEN]    = COMPOUND_STRING("Flat, samey stats. Not recommended."),
    [BASE_STAT_SPREAD_NATURAL] = COMPOUND_STRING("Similar variance to the base game."),
    [BASE_STAT_SPREAD_VARIED]  = COMPOUND_STRING("Larger stat differences than vanilla."),
    [BASE_STAT_SPREAD_SPIKY]   = COMPOUND_STRING("High highs, low lows. Unstable."),
    [BASE_STAT_SPREAD_EXTREME] = COMPOUND_STRING("Anything goes. Expect insanity."),
};

struct ModeRowInfo
{
    const u8 *const *names;
    const u8 *const *descriptions;
    const u8 *inactiveHelp;
    u16 features; // Active while any of these are on
    bool8 noWrap;
};

static const struct ModeRowInfo sModeRows[RANDOMIZER_MODE_COUNT] =
{
    [RANDOMIZER_MODE_SPECIES] =
    {
        .names = sSpeciesModeNames,
        .descriptions = sSpeciesModeDescriptions,
        .inactiveHelp = COMPOUND_STRING("Turn on a Pokémon randomizer first."),
        .features = (1 << RANDOMIZER_FEATURE_WILD_MON) | (1 << RANDOMIZER_FEATURE_TRAINER_MON)
                  | (1 << RANDOMIZER_FEATURE_STATIC_MON) | (1 << RANDOMIZER_FEATURE_STARTERS),
    },
    [RANDOMIZER_MODE_WILD_ONE_TO_ONE] =
    {
        .names = sWildModeNames,
        .descriptions = sWildModeDescriptions,
        .inactiveHelp = COMPOUND_STRING("Turn on WILD POKéMON to use this."),
        .features = 1 << RANDOMIZER_FEATURE_WILD_MON,
    },
    [RANDOMIZER_MODE_STARTER_THREE_STAGE] =
    {
        .names = sStarterStagesNames,
        .descriptions = sStarterStagesDescriptions,
        .inactiveHelp = COMPOUND_STRING("Turn on STARTERS to use this."),
        .features = 1 << RANDOMIZER_FEATURE_STARTERS,
    },
    [RANDOMIZER_MODE_STARTER_TIER] =
    {
        .names = sStarterTierNames,
        .descriptions = sStarterTierDescriptions,
        .inactiveHelp = COMPOUND_STRING("Turn on STARTERS to use this."),
        .features = 1 << RANDOMIZER_FEATURE_STARTERS,
        .noWrap = TRUE, // Weakest to strongest
    },
    [RANDOMIZER_MODE_LEARNSET] =
    {
        .names = sLearnsetModeNames,
        .descriptions = sLearnsetModeDescriptions,
        .inactiveHelp = COMPOUND_STRING("Turn on LEARNSETS to use this."),
        .features = 1 << RANDOMIZER_FEATURE_LEARNSET,
    },
    [RANDOMIZER_MODE_LEARNSET_BIAS] =
    {
        .names = sLearnsetBiasNames,
        .descriptions = sLearnsetBiasDescriptions,
        .inactiveHelp = COMPOUND_STRING("Turn on LEARNSETS to use this."),
        .features = 1 << RANDOMIZER_FEATURE_LEARNSET,
    },
    [RANDOMIZER_MODE_FIELD_ITEMS] =
    {
        .names = sFieldItemModeNames,
        .descriptions = sFieldItemModeDescriptions,
        .inactiveHelp = COMPOUND_STRING("Turn on FIELD ITEMS to use this."),
        .features = 1 << RANDOMIZER_FEATURE_FIELD_ITEMS,
    },
    [RANDOMIZER_MODE_TYPES] =
    {
        .names = sTypeModeNames,
        .descriptions = sTypeModeDescriptions,
        .inactiveHelp = COMPOUND_STRING("Turn on TYPES to use this."),
        .features = 1 << RANDOMIZER_FEATURE_TYPES,
    },
    [RANDOMIZER_MODE_BASE_STATS] =
    {
        .names = sBaseStatModeNames,
        .descriptions = sBaseStatModeDescriptions,
        .inactiveHelp = COMPOUND_STRING("Turn on BASE STATS to use this."),
        .features = 1 << RANDOMIZER_FEATURE_BASE_STATS,
    },
    [RANDOMIZER_MODE_BASE_STAT_SPREAD] =
    {
        .names = sBaseStatSpreadNames,
        .descriptions = sBaseStatSpreadDescriptions,
        .inactiveHelp = COMPOUND_STRING("Turn on BASE STATS to use this."),
        .features = 1 << RANDOMIZER_FEATURE_BASE_STATS,
        .noWrap = TRUE, // Least to most change
    },
};

static const struct SettingsRow sRandomizerRows[] =
{
    {ROW_RANDOMIZER_FEATURE, RANDOMIZER_FEATURE_WILD_MON,    COMPOUND_STRING("WILD POKéMON"),   COMPOUND_STRING("Randomize wild Pokémon.")},
    {ROW_RANDOMIZER_FEATURE, RANDOMIZER_FEATURE_TRAINER_MON, COMPOUND_STRING("TRAINERS"),       COMPOUND_STRING("Randomize trainers' Pokémon.")},
    {ROW_RANDOMIZER_FEATURE, RANDOMIZER_FEATURE_STATIC_MON,  COMPOUND_STRING("STATIC POKéMON"), COMPOUND_STRING("Randomize static encounters.")},
    {ROW_RANDOMIZER_FEATURE, RANDOMIZER_FEATURE_STARTERS,    COMPOUND_STRING("STARTERS"),       COMPOUND_STRING("Randomize starter Pokémon.")},
    {ROW_RANDOMIZER_FEATURE, RANDOMIZER_FEATURE_FIELD_ITEMS, COMPOUND_STRING("FIELD ITEMS"),    COMPOUND_STRING("Randomize item pickups.")},
    {ROW_RANDOMIZER_FEATURE, RANDOMIZER_FEATURE_LEARNSET,    COMPOUND_STRING("LEARNSETS"),      COMPOUND_STRING("Randomize level-up moves.")},
    {ROW_RANDOMIZER_FEATURE, RANDOMIZER_FEATURE_ABILITIES,   COMPOUND_STRING("ABILITIES"),      COMPOUND_STRING("Randomize Pokémon abilities.")},
    {ROW_RANDOMIZER_FEATURE, RANDOMIZER_FEATURE_TYPES,       COMPOUND_STRING("TYPES"),          COMPOUND_STRING("Randomize Pokémon types.")},
    {ROW_RANDOMIZER_FEATURE, RANDOMIZER_FEATURE_BASE_STATS,  COMPOUND_STRING("BASE STATS"),     COMPOUND_STRING("Randomize base stats. BSTs unchanged.")},
    {ROW_PAGE,               PAGE_RANDOMIZER_MODES,          COMPOUND_STRING("SETTINGS"),       COMPOUND_STRING("Choose how each randomizer works.")},
    {ROW_SEED,               0,                              COMPOUND_STRING("SEED"),           COMPOUND_STRING("{A_BUTTON} Edit. 0 uses your ID No.")},
};

static const struct SettingsRow sRandomizerModeRows[] =
{
    {ROW_RANDOMIZER_MODE, RANDOMIZER_MODE_SPECIES,             COMPOUND_STRING("SPECIES MODE"),   NULL},
    {ROW_RANDOMIZER_MODE, RANDOMIZER_MODE_WILD_ONE_TO_ONE,     COMPOUND_STRING("WILD MODE"),      NULL},
    {ROW_RANDOMIZER_MODE, RANDOMIZER_MODE_STARTER_THREE_STAGE, COMPOUND_STRING("STARTER STAGES"), NULL},
    {ROW_RANDOMIZER_MODE, RANDOMIZER_MODE_STARTER_TIER,        COMPOUND_STRING("STARTER TIER"),   NULL},
    {ROW_RANDOMIZER_MODE, RANDOMIZER_MODE_LEARNSET,            COMPOUND_STRING("LEARNSET MODE"),  NULL},
    {ROW_RANDOMIZER_MODE, RANDOMIZER_MODE_LEARNSET_BIAS,       COMPOUND_STRING("MOVE BIAS"),      NULL},
    {ROW_RANDOMIZER_MODE, RANDOMIZER_MODE_FIELD_ITEMS,         COMPOUND_STRING("ITEM MODE"),      NULL},
    {ROW_RANDOMIZER_MODE, RANDOMIZER_MODE_TYPES,               COMPOUND_STRING("TYPE MODE"),      NULL},
    {ROW_RANDOMIZER_MODE, RANDOMIZER_MODE_BASE_STATS,          COMPOUND_STRING("STAT MODE"),      NULL},
    {ROW_RANDOMIZER_MODE, RANDOMIZER_MODE_BASE_STAT_SPREAD,    COMPOUND_STRING("STAT SPREAD"),    NULL},
};
#endif // RANDOMIZER_AVAILABLE

static const struct SettingsRow sMainRows[] =
{
#if RANDOMIZER_AVAILABLE == TRUE
    {ROW_PAGE,         PAGE_RANDOMIZER, COMPOUND_STRING("RANDOMIZER"),   COMPOUND_STRING("Shuffle Pokémon, moves, items, etc.")},
#endif
    {ROW_FORCED_SHINY, 0,               COMPOUND_STRING("FORCED SHINY"), COMPOUND_STRING("Wild and gift Pokémon are always Shiny.")},
    {ROW_START_GAME,   0,               COMPOUND_STRING("START GAME"),   COMPOUND_STRING("Begin your adventure.")},
};

static const struct SettingsPage sPages[PAGE_COUNT] =
{
    [PAGE_MAIN]             = {COMPOUND_STRING("GAME SETTINGS"),    sMainRows,           ARRAY_COUNT(sMainRows),           PAGE_MAIN},
#if RANDOMIZER_AVAILABLE == TRUE
    [PAGE_RANDOMIZER]       = {COMPOUND_STRING("RANDOMIZER"),       sRandomizerRows,     ARRAY_COUNT(sRandomizerRows),     PAGE_MAIN},
    [PAGE_RANDOMIZER_MODES] = {COMPOUND_STRING("RANDOMIZER MODES"), sRandomizerModeRows, ARRAY_COUNT(sRandomizerModeRows), PAGE_RANDOMIZER},
#endif
};

static const struct BgTemplate sBgTemplates[] =
{
    {
        .bg = 1,
        .charBaseIndex = 1,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 0,
        .charBaseIndex = 1,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    },
};

// List on BG0 (darkened except for the selected row), everything else on BG1
static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_TITLE] = {
        .bg = 1,
        .tilemapLeft = 1,
        .tilemapTop = 0,
        .width = TITLE_WIDTH,
        .height = 2,
        .paletteNum = TEXT_PALETTE,
        .baseBlock = 1
    },
    [WIN_LIST] = {
        .bg = 0,
        .tilemapLeft = LIST_LEFT,
        .tilemapTop = LIST_TOP,
        .width = LIST_WIDTH,
        .height = VISIBLE_ROWS * 2,
        .paletteNum = TEXT_PALETTE,
        .baseBlock = 1 + TITLE_WIDTH * 2
    },
    [WIN_HELP] = {
        .bg = 1,
        .tilemapLeft = LIST_LEFT,
        .tilemapTop = HELP_TOP,
        .width = LIST_WIDTH,
        .height = 2,
        .paletteNum = STD_PALETTE,
        .baseBlock = 1 + TITLE_WIDTH * 2 + LIST_WIDTH * VISIBLE_ROWS * 2
    },
    DUMMY_WIN_TEMPLATE
};

bool32 ShouldShowGameSettingsMenu(void)
{
    // Skip if START GAME is the only row
    return gSaveBlock2Ptr->customizationUnlocked && ARRAY_COUNT(sMainRows) > 1;
}

// Non-randomizer choices, saved by ApplyNewGameSettings
static EWRAM_DATA bool8 sForcedShiny = FALSE;

void ResetNewGameSettings(void)
{
    sForcedShiny = FALSE;
}

void ApplyNewGameSettings(void)
{
    if (sForcedShiny)
        FlagSet(P_FLAG_FORCE_SHINY);
}

static void MainCB2(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

// Inner area in tiles
static void DrawFrame(u8 left, u8 top, u8 width, u8 height)
{
    FillBgTilemapBufferRect(1, FRAME_TILE_BASE + 0, left - 1,     top - 1,      1,     1,      FRAME_PALETTE);
    FillBgTilemapBufferRect(1, FRAME_TILE_BASE + 1, left,         top - 1,      width, 1,      FRAME_PALETTE);
    FillBgTilemapBufferRect(1, FRAME_TILE_BASE + 2, left + width, top - 1,      1,     1,      FRAME_PALETTE);
    FillBgTilemapBufferRect(1, FRAME_TILE_BASE + 3, left - 1,     top,          1,     height, FRAME_PALETTE);
    FillBgTilemapBufferRect(1, FRAME_TILE_BASE + 5, left + width, top,          1,     height, FRAME_PALETTE);
    FillBgTilemapBufferRect(1, FRAME_TILE_BASE + 6, left - 1,     top + height, 1,     1,      FRAME_PALETTE);
    FillBgTilemapBufferRect(1, FRAME_TILE_BASE + 7, left,         top + height, width, 1,      FRAME_PALETTE);
    FillBgTilemapBufferRect(1, FRAME_TILE_BASE + 8, left + width, top + height, 1,     1,      FRAME_PALETTE);
}

void CB2_InitGameSettingsMenu(void)
{
    switch (gMain.state)
    {
    default:
    case 0:
        SetVBlankCallback(NULL);
        FreeAllWindowBuffers();
        sMenu = AllocZeroed(sizeof(*sMenu));
        sMenu->scrollArrowTaskId = TASK_NONE;
        gMain.state++;
        break;
    case 1:
        DmaClearLarge16(3, (void *)(VRAM), VRAM_SIZE, 0x1000);
        DmaClear32(3, OAM, OAM_SIZE);
        DmaClear16(3, PLTT, PLTT_SIZE);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        ChangeBgX(0, 0, BG_COORD_SET);
        ChangeBgY(0, 0, BG_COORD_SET);
        ChangeBgX(1, 0, BG_COORD_SET);
        ChangeBgY(1, 0, BG_COORD_SET);
        InitWindows(sWindowTemplates);
        DeactivateAllTextPrinters();
        // WIN0 is the selected row, the rest of BG0 is darkened
        SetGpuReg(REG_OFFSET_WIN0H, 0);
        SetGpuReg(REG_OFFSET_WIN0V, 0);
        SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG0 | WININ_WIN0_OBJ);
        SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_OBJ | WINOUT_WIN01_CLR);
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_DARKEN);
        SetGpuReg(REG_OFFSET_BLDALPHA, 0);
        SetGpuReg(REG_OFFSET_BLDY, 4);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        ShowBg(0);
        ShowBg(1);
        gMain.state++;
        break;
    case 2:
        ResetPaletteFade();
        ScanlineEffect_Stop();
        ResetTasks();
        ResetSpriteData();
        FreeAllSpritePalettes();
        gMain.state++;
        break;
    case 3:
        LoadBgTiles(1, GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->tiles, 0x120, FRAME_TILE_BASE);
        LoadPalette(sBgColor, BG_PLTT_ID(0), sizeof(sBgColor));
        LoadPalette(GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->pal, BG_PLTT_ID(FRAME_PALETTE), PLTT_SIZE_4BPP);
        LoadPalette(sTextPal, BG_PLTT_ID(TEXT_PALETTE), sizeof(sTextPal));
        LoadPalette(gStandardMenuPalette, BG_PLTT_ID(STD_PALETTE), PLTT_SIZE_4BPP);
        gMain.state++;
        break;
    case 4:
        DrawFrame(LIST_LEFT, LIST_TOP, LIST_WIDTH, VISIBLE_ROWS * 2);
        DrawFrame(LIST_LEFT, HELP_TOP, LIST_WIDTH, 2);
        CopyBgTilemapBufferToVram(1);
        PutWindowTilemap(WIN_TITLE);
        PutWindowTilemap(WIN_LIST);
        PutWindowTilemap(WIN_HELP);
        OpenPage(PAGE_MAIN, 0);
        gMain.state++;
        break;
    case 5:
        CreateTask(Task_GameSettingsFadeIn, 0);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB);
        SetMainCallback2(MainCB2);
        return;
    }
}

#if RANDOMIZER_AVAILABLE == TRUE
static bool32 GetFeatureValue(enum RandomizerFeature feature)
{
    u32 setting = GetRandomizerFeatureSetting(feature);

    if (setting != RANDOMIZER_PER_SAVE)
        return setting;
    return (gRandomizerNewGameSettings.features >> feature) & 1;
}

static u32 GetModeValue(enum RandomizerMode mode)
{
    u32 setting = GetRandomizerModeSetting(mode);

    if (setting != RANDOMIZER_PER_SAVE)
        return setting;
    return gRandomizerNewGameSettings.modes[mode];
}

// One bit per enum RandomizerFeature
static u32 GetFeaturesOn(void)
{
    u32 features = 0;

    for (u32 i = 0; i < RANDOMIZER_FEATURE_COUNT; i++)
    {
        if (GetFeatureValue(i))
            features |= 1 << i;
    }
    return features;
}

static bool32 ChangeModeValue(enum RandomizerMode mode, s32 delta)
{
    u8 *value = &gRandomizerNewGameSettings.modes[mode];
    u32 count = GetRandomizerModeCount(mode);

    if (!sModeRows[mode].noWrap)
        *value = (*value + count + delta) % count;
    else if ((delta < 0 && *value == 0) || (delta > 0 && *value == count - 1))
        return FALSE;
    else
        *value += delta;
    return TRUE;
}

static void SeedToHexString(u8 *dest, u32 seed)
{
    for (u32 i = 0; i < SEED_DIGITS; i++)
    {
        u32 digit = (seed >> (28 - 4 * i)) & 0xF;
        dest[i] = (digit < 10) ? CHAR_0 + digit : CHAR_A + digit - 10;
    }
    dest[SEED_DIGITS] = EOS;
}
#endif // RANDOMIZER_AVAILABLE

// Locked by config
static bool32 IsRowLocked(const struct SettingsRow *row)
{
    switch (row->type)
    {
    case ROW_FORCED_SHINY:
        return P_FLAG_FORCE_SHINY == 0;
#if RANDOMIZER_AVAILABLE == TRUE
    case ROW_RANDOMIZER_FEATURE:
        return GetRandomizerFeatureSetting(row->param) != RANDOMIZER_PER_SAVE;
    case ROW_RANDOMIZER_MODE:
        return GetRandomizerModeSetting(row->param) != RANDOMIZER_PER_SAVE;
#endif
    default:
        return FALSE;
    }
}

// Mode rows are dimmed while their feature is off
static bool32 IsRowInactive(const struct SettingsRow *row)
{
    switch (row->type)
    {
    case ROW_PAGE:
        // Pages are dimmed if all of their rows are
        for (u32 i = 0; i < sPages[row->param].rowCount; i++)
        {
            if (!IsRowInactive(&sPages[row->param].rows[i]))
                return FALSE;
        }
        return TRUE;
#if RANDOMIZER_AVAILABLE == TRUE
    case ROW_RANDOMIZER_MODE:
        return !(GetFeaturesOn() & sModeRows[row->param].features);
#endif
    default:
        return FALSE;
    }
}

#if RANDOMIZER_AVAILABLE == TRUE
static const u8 *GetInactiveRowHelp(const struct SettingsRow *row)
{
    switch (row->type)
    {
    case ROW_PAGE:
        return COMPOUND_STRING("Turn on a randomizer that has modes.");
    default:
        return sModeRows[row->param].inactiveHelp;
    }
}
#endif

// Left/Right rows show arrows around their value while selected
static bool32 IsRowChangedWithLeftRight(const struct SettingsRow *row)
{
    switch (row->type)
    {
    case ROW_FORCED_SHINY:
#if RANDOMIZER_AVAILABLE == TRUE
    case ROW_RANDOMIZER_FEATURE:
    case ROW_RANDOMIZER_MODE:
#endif
        return !IsRowLocked(row) && !IsRowInactive(row);
    default:
        return FALSE;
    }
}

static const u8 *GetRowValueText(const struct SettingsRow *row, u8 *buffer)
{
    switch (row->type)
    {
    case ROW_FORCED_SHINY:
        return sForcedShiny ? sText_On : sText_Off;
#if RANDOMIZER_AVAILABLE == TRUE
    case ROW_PAGE:
        if (row->param == PAGE_RANDOMIZER)
            return GetFeaturesOn() ? sText_On : sText_Off;
        return NULL;
    case ROW_RANDOMIZER_FEATURE:
        return GetFeatureValue(row->param) ? sText_On : sText_Off;
    case ROW_RANDOMIZER_MODE:
        return sModeRows[row->param].names[GetModeValue(row->param)];
    case ROW_SEED:
        if (gRandomizerNewGameSettings.seed == 0)
            return sText_SeedTrainerId;
        SeedToHexString(buffer, gRandomizerNewGameSettings.seed);
        return buffer;
#endif
    default:
        return NULL;
    }
}

#if RANDOMIZER_AVAILABLE == TRUE
// Digits are drawn separately to highlight the selected one
static void DrawSeedDigits(u8 y)
{
    u8 digits[SEED_DIGITS + 1];
    u8 digit[2];
    u32 i, x, width = 0;

    SeedToHexString(digits, gRandomizerNewGameSettings.seed);
    digit[1] = EOS;
    for (i = 0; i < SEED_DIGITS; i++)
    {
        digit[0] = digits[i];
        width += GetStringWidth(FONT_NORMAL, digit, 0);
    }

    x = LIST_WIDTH * 8 - 8 - width;
    for (i = 0; i < SEED_DIGITS; i++)
    {
        digit[0] = digits[i];
        AddTextPrinterParameterized3(WIN_LIST, FONT_NORMAL, x, y + 1,
                                     (i == sMenu->seedDigit) ? sTextColor_Cursor : sTextColor_Value, TEXT_SKIP_DRAW, digit);
        x += GetStringWidth(FONT_NORMAL, digit, 0);
    }
}
#endif // RANDOMIZER_AVAILABLE

static void DrawRow(u32 rowIndex, u8 y)
{
    const struct SettingsRow *row = &sPages[sMenu->page].rows[rowIndex];
    bool32 dimmed = IsRowLocked(row) || IsRowInactive(row);
    u8 buffer[32];
    const u8 *value;

    AddTextPrinterParameterized3(WIN_LIST, FONT_NORMAL, 8, y + 1, dimmed ? sTextColor_Locked : sTextColor_Label, TEXT_SKIP_DRAW, row->label);

#if RANDOMIZER_AVAILABLE == TRUE
    if (row->type == ROW_SEED && sMenu->editingSeed)
    {
        DrawSeedDigits(y);
        return;
    }
#endif

    value = GetRowValueText(row, buffer);
    if (value == NULL)
        return;

    if (rowIndex == sMenu->cursor && IsRowChangedWithLeftRight(row))
    {
        u8 *end = StringCopy(buffer, sText_LeftArrow);
        end = StringCopy(end, value);
        StringCopy(end, sText_RightArrow);
        value = buffer;
    }
    AddTextPrinterParameterized3(WIN_LIST, FONT_NORMAL, GetStringRightAlignXOffset(FONT_NORMAL, value, LIST_WIDTH * 8 - 8), y + 1,
                                 dimmed ? sTextColor_Locked : sTextColor_Value, TEXT_SKIP_DRAW, value);
}

static void DrawPage(void)
{
    const struct SettingsPage *page = &sPages[sMenu->page];
    const struct SettingsRow *row = &page->rows[sMenu->cursor];
    const u8 *help = row->description;
    u32 i;

    FillWindowPixelBuffer(WIN_TITLE, PIXEL_FILL(0));
    AddTextPrinterParameterized3(WIN_TITLE, FONT_NORMAL, 8, 1, sTextColor_Title, TEXT_SKIP_DRAW, page->title);
    CopyWindowToVram(WIN_TITLE, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_LIST, PIXEL_FILL(1));
    for (i = 0; i < VISIBLE_ROWS && sMenu->scroll + i < page->rowCount; i++)
        DrawRow(sMenu->scroll + i, i * ROW_HEIGHT);
    CopyWindowToVram(WIN_LIST, COPYWIN_FULL);

    if (IsRowLocked(row))
        help = sText_Locked;
#if RANDOMIZER_AVAILABLE == TRUE
    else if (IsRowInactive(row))
        help = GetInactiveRowHelp(row);
    else if (row->type == ROW_SEED && sMenu->editingSeed)
        help = sText_SeedEditHelp;
    else if (row->type == ROW_RANDOMIZER_MODE)
        help = sModeRows[row->param].descriptions[GetModeValue(row->param)];
#endif
    FillWindowPixelBuffer(WIN_HELP, PIXEL_FILL(1));
    if (help != NULL)
        AddTextPrinterParameterized3(WIN_HELP, FONT_NARROW, 4, 1, sTextColor_Help, TEXT_SKIP_DRAW, help);
    CopyWindowToVram(WIN_HELP, COPYWIN_FULL);

    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(LIST_LEFT * 8, (LIST_LEFT + LIST_WIDTH) * 8));
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(LIST_TOP * 8 + (sMenu->cursor - sMenu->scroll) * ROW_HEIGHT,
                                          LIST_TOP * 8 + (sMenu->cursor - sMenu->scroll + 1) * ROW_HEIGHT));
}

static void KeepCursorVisible(void)
{
    if (sMenu->cursor < sMenu->scroll)
        sMenu->scroll = sMenu->cursor;
    else if (sMenu->cursor >= sMenu->scroll + VISIBLE_ROWS)
        sMenu->scroll = sMenu->cursor - VISIBLE_ROWS + 1;
}

static void OpenPage(u8 page, u8 cursor)
{
    u8 rowCount = sPages[page].rowCount;

    if (sMenu->scrollArrowTaskId != TASK_NONE)
    {
        RemoveScrollIndicatorArrowPair(sMenu->scrollArrowTaskId);
        sMenu->scrollArrowTaskId = TASK_NONE;
    }

    sMenu->page = page;
    sMenu->cursor = cursor;
    sMenu->scroll = 0;
    sMenu->editingSeed = FALSE;
    KeepCursorVisible();

    if (rowCount > VISIBLE_ROWS)
    {
        struct ScrollArrowsTemplate arrows =
        {
            .firstArrowType = SCROLL_ARROW_UP,
            .firstX = DISPLAY_WIDTH / 2,
            .firstY = LIST_TOP * 8 - 4,
            .secondArrowType = SCROLL_ARROW_DOWN,
            .secondX = DISPLAY_WIDTH / 2,
            .secondY = (LIST_TOP + VISIBLE_ROWS * 2) * 8 + 4,
            .fullyUpThreshold = 0,
            .fullyDownThreshold = rowCount - VISIBLE_ROWS,
            .tileTag = TAG_SCROLL_ARROW,
            .palTag = TAG_SCROLL_ARROW,
            .palNum = 0,
        };
        sMenu->scrollArrowTaskId = AddScrollIndicatorArrowPair(&arrows, &sMenu->scroll);
    }
    DrawPage();
}

// Returns TRUE if the value changed
static bool32 ChangeRowValue(const struct SettingsRow *row, s32 delta)
{
    if (IsRowLocked(row) || IsRowInactive(row))
        return FALSE;

    switch (row->type)
    {
    case ROW_FORCED_SHINY:
        sForcedShiny ^= 1;
        return TRUE;
#if RANDOMIZER_AVAILABLE == TRUE
    case ROW_RANDOMIZER_FEATURE:
        gRandomizerNewGameSettings.features ^= 1 << row->param;
        return TRUE;
    case ROW_RANDOMIZER_MODE:
        return ChangeModeValue(row->param, delta);
#endif
    default:
        return FALSE;
    }
}

#if RANDOMIZER_AVAILABLE == TRUE
static void HandleSeedEditInput(void)
{
    u32 shift = 28 - 4 * sMenu->seedDigit;
    u32 digit = (gRandomizerNewGameSettings.seed >> shift) & 0xF;

    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        sMenu->editingSeed = FALSE;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        gRandomizerNewGameSettings.seed = sMenu->seedBackup;
        sMenu->editingSeed = FALSE;
    }
    else if (JOY_NEW(DPAD_LEFT))
    {
        sMenu->seedDigit = (sMenu->seedDigit + SEED_DIGITS - 1) % SEED_DIGITS;
    }
    else if (JOY_NEW(DPAD_RIGHT))
    {
        sMenu->seedDigit = (sMenu->seedDigit + 1) % SEED_DIGITS;
    }
    else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
    {
        digit = (digit + (JOY_REPEAT(DPAD_UP) ? 1 : 0xF)) & 0xF;
        gRandomizerNewGameSettings.seed = (gRandomizerNewGameSettings.seed & ~(0xFu << shift)) | (digit << shift);
    }
    else
    {
        return;
    }
    DrawPage();
}
#endif // RANDOMIZER_AVAILABLE

static void ExitMenu(u8 taskId, MainCallback callback)
{
    gMain.savedCallback = callback;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_GameSettingsFadeOut;
}

static void Task_GameSettingsFadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_GameSettingsHandleInput;
}

static void Task_GameSettingsHandleInput(u8 taskId)
{
    const struct SettingsPage *page = &sPages[sMenu->page];
    const struct SettingsRow *row = &page->rows[sMenu->cursor];

#if RANDOMIZER_AVAILABLE == TRUE
    if (sMenu->editingSeed)
    {
        HandleSeedEditInput();
        return;
    }
#endif

    if (JOY_NEW(A_BUTTON))
    {
        switch (row->type)
        {
        case ROW_START_GAME:
            PlaySE(SE_SELECT);
            ExitMenu(taskId, CB2_NewGameIntroFromGameSettings);
            break;
        case ROW_PAGE:
            if (IsRowInactive(row))
                break;
            PlaySE(SE_SELECT);
            sMenu->returnCursors[sMenu->page] = sMenu->cursor;
            OpenPage(row->param, 0);
            break;
#if RANDOMIZER_AVAILABLE == TRUE
        case ROW_SEED:
            PlaySE(SE_SELECT);
            sMenu->editingSeed = TRUE;
            sMenu->seedDigit = 0;
            sMenu->seedBackup = gRandomizerNewGameSettings.seed;
            DrawPage();
            break;
#endif
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (sMenu->page != PAGE_MAIN)
            OpenPage(sPages[sMenu->page].parent, sMenu->returnCursors[sPages[sMenu->page].parent]);
        else
            ExitMenu(taskId, CB2_ReinitMainMenu);
    }
    else if (JOY_REPEAT(DPAD_UP))
    {
        sMenu->cursor = (sMenu->cursor > 0) ? sMenu->cursor - 1 : page->rowCount - 1;
        KeepCursorVisible();
        DrawPage();
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        sMenu->cursor = (sMenu->cursor < page->rowCount - 1) ? sMenu->cursor + 1 : 0;
        KeepCursorVisible();
        DrawPage();
    }
    else if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        if (ChangeRowValue(row, JOY_NEW(DPAD_RIGHT) ? 1 : -1))
            DrawPage();
    }
}

static void Task_GameSettingsFadeOut(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    if (sMenu->scrollArrowTaskId != TASK_NONE)
        RemoveScrollIndicatorArrowPair(sMenu->scrollArrowTaskId);
    FREE_AND_SET_NULL(sMenu);
    FreeAllWindowBuffers();
    DestroyTask(taskId);
    SetMainCallback2(gMain.savedCallback);
}
