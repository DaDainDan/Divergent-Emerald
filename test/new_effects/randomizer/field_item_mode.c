#include "global.h"
#include "event_data.h"
#include "item.h"
#include "randomizer.h"
#include "constants/items.h"
#include "test/test.h"

#if RANDOMIZER_AVAILABLE == TRUE

static void SetFieldItemRandomizer(enum RandomizerFieldItemMode mode)
{
    FlagSet(RANDOMIZER_FLAG_FIELD_ITEMS);
    VarSet(RANDOMIZER_VAR_FIELD_ITEM_MODE, mode);
}

TEST("(Randomizer) Grouped item mode never rerolls Rare Candy")
{
    SetFieldItemRandomizer(FIELD_ITEMS_GROUPED);
    for (u32 localId = 0; localId < 64; localId++)
        EXPECT_EQ(RandomizeFoundItem(ITEM_RARE_CANDY, 1, 0, localId), ITEM_RARE_CANDY);
}

TEST("(Randomizer) Grouped item mode keeps premium items in the premium pool")
{
    enum Item item;
    bool32 rolledGoldBottleCap = FALSE;
    PARAMETRIZE { item = ITEM_ABILITY_PATCH; }
    PARAMETRIZE { item = ITEM_ABILITY_CAPSULE; }
    PARAMETRIZE { item = ITEM_GOLD_BOTTLE_CAP; }
    PARAMETRIZE { item = ITEM_MASTER_BALL; }

    SetFieldItemRandomizer(FIELD_ITEMS_GROUPED);
    for (u32 localId = 0; localId < 64; localId++)
    {
        enum Item result = RandomizeFoundItem(item, 1, 0, localId);
        EXPECT_EQ(GetFieldItemPool(result), FIELD_ITEM_POOL_PREMIUM);
        if (result == ITEM_GOLD_BOTTLE_CAP)
            rolledGoldBottleCap = TRUE;
    }
    EXPECT(rolledGoldBottleCap);
}

TEST("(Randomizer) Grouped item mode keeps Poké Balls and Berries in their pockets")
{
    SetFieldItemRandomizer(FIELD_ITEMS_GROUPED);
    for (u32 localId = 0; localId < 64; localId++)
    {
        enum Item ball = RandomizeFoundItem(ITEM_ULTRA_BALL, 1, 0, localId);
        EXPECT_EQ(GetItemPocket(ball), POCKET_POKE_BALLS);
        EXPECT_NE(ball, ITEM_MASTER_BALL);
        EXPECT_EQ(GetItemPocket(RandomizeFoundItem(ITEM_ORAN_BERRY, 1, 0, localId)), POCKET_BERRIES);
    }
}

TEST("(Randomizer) Grouped item mode shares one pool between health, status and PP recovery")
{
    u16 item;
    PARAMETRIZE { item = ITEM_POTION; }
    PARAMETRIZE { item = ITEM_ANTIDOTE; }
    PARAMETRIZE { item = ITEM_ETHER; }

    SetFieldItemRandomizer(FIELD_ITEMS_GROUPED);
    for (u32 localId = 0; localId < 64; localId++)
        EXPECT_EQ(GetFieldItemPool(RandomizeFoundItem(item, 1, 0, localId)), FIELD_ITEM_POOL_RECOVERY);
}

TEST("(Randomizer) Grouped item mode keeps Exp. Candies apart from Rare Candy")
{
    SetFieldItemRandomizer(FIELD_ITEMS_GROUPED);
    for (u32 localId = 0; localId < 64; localId++)
    {
        enum Item result = RandomizeFoundItem(ITEM_EXP_CANDY_XL, 1, 0, localId);
        EXPECT_EQ(GetFieldItemPool(result), FIELD_ITEM_POOL_LEVEL_UP);
        EXPECT_NE(result, ITEM_RARE_CANDY);
    }
}

TEST("(Randomizer) Grouped item mode can roll a Bottle Cap from a valuable item")
{
    bool32 rolledBottleCap = FALSE;

    SetFieldItemRandomizer(FIELD_ITEMS_GROUPED);
    for (u32 localId = 0; localId < 256; localId++)
    {
        enum Item result = RandomizeFoundItem(ITEM_NUGGET, 1, 0, localId);
        EXPECT_EQ(GetFieldItemPool(result), FIELD_ITEM_POOL_VALUABLE);
        if (result == ITEM_BOTTLE_CAP)
            rolledBottleCap = TRUE;
    }
    EXPECT(rolledBottleCap);
}

TEST("(Randomizer) Key Items and TMs keep their rules in both item modes")
{
    enum RandomizerFieldItemMode mode;
    PARAMETRIZE { mode = FIELD_ITEMS_RANDOM; }
    PARAMETRIZE { mode = FIELD_ITEMS_GROUPED; }

    SetFieldItemRandomizer(mode);
    for (u32 localId = 0; localId < 64; localId++)
    {
        EXPECT_EQ(RandomizeFoundItem(ITEM_ESCAPE_ROPE, 1, 0, localId), ITEM_ESCAPE_ROPE);
        EXPECT_EQ(GetItemPocket(RandomizeFoundItem(ITEM_TM01, 1, 0, localId)), POCKET_TM_HM);
    }
}

TEST("(Randomizer) Hidden items are seeded by their flag, not the last selected object")
{
    enum Item first, second;

    SetFieldItemRandomizer(FIELD_ITEMS_RANDOM);
    gSpecialVar_0x8004 = FLAG_HIDDEN_ITEMS_START + 5;
    gObjectEvents[0].localId = 1;
    gObjectEvents[3].localId = 2;

    gSelectedObjectEvent = 0;
    gSpecialVar_0x8005 = ITEM_POTION;
    FindHiddenItemRandomize_NativeCall(NULL);
    first = gSpecialVar_0x8005;

    gSelectedObjectEvent = 3;
    gSpecialVar_0x8005 = ITEM_POTION;
    FindHiddenItemRandomize_NativeCall(NULL);
    second = gSpecialVar_0x8005;

    EXPECT_EQ(first, second);
}

#endif // RANDOMIZER_AVAILABLE
