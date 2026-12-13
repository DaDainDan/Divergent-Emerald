#include "global.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "test/test.h"

static void ClearFusionPartners(void)
{
    for (u32 i = 0; i < MAX_FUSION_PARTNERS; i++)
        ZeroBoxMonData(&gPokemonStoragePtr->fusionPartners[i]);
}

TEST("Fused partners get their own ability slots back in either fusion order")
{
    struct Pokemon mon, partner, restored;
    enum Species species = SPECIES_NONE, partnerSpecies = SPECIES_NONE;
    u32 abilityNum = 2, partnerAbilityNum = 1;
    u32 illumiseAbilityNum, volbeatAbilityNum;
    enum Species duo = SPECIES_FIREFLY_DUO;

    PARAMETRIZE { species = SPECIES_VOLBEAT;  partnerSpecies = SPECIES_ILLUMISE; }
    PARAMETRIZE { species = SPECIES_ILLUMISE; partnerSpecies = SPECIES_VOLBEAT; }

    illumiseAbilityNum = (species == SPECIES_ILLUMISE) ? abilityNum : partnerAbilityNum;
    volbeatAbilityNum = (species == SPECIES_VOLBEAT) ? abilityNum : partnerAbilityNum;

    ClearFusionPartners();
    CreateRandomMonWithIVs(&mon, species, 50, 0);
    CreateRandomMonWithIVs(&partner, partnerSpecies, 50, 0);
    SetMonData(&mon, MON_DATA_ABILITY_NUM, &abilityNum);
    SetMonData(&partner, MON_DATA_ABILITY_NUM, &partnerAbilityNum);

    EXPECT(StoreFusionPartner(&mon, &partner, duo));
    SetMonData(&mon, MON_DATA_SPECIES, &duo);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_ABILITY_NUM), illumiseAbilityNum);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_FUSION_ABILITY_NUM), volbeatAbilityNum);

    EXPECT(TakeFusionPartner(&mon, species, &restored));
    SetMonData(&mon, MON_DATA_SPECIES, &species);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_ABILITY_NUM), abilityNum);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_FUSION_ABILITY_NUM), 0);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_FUSION_PARTNER_SLOT), 0);
    EXPECT_EQ(GetMonData(&restored, MON_DATA_SPECIES), partnerSpecies);
    EXPECT_EQ(GetMonData(&restored, MON_DATA_ABILITY_NUM), partnerAbilityNum);
    EXPECT_EQ(GetMonData(&restored, MON_DATA_PERSONALITY), GetMonData(&partner, MON_DATA_PERSONALITY));
}

TEST("Fusion partner storage holds MAX_FUSION_PARTNERS partners")
{
    struct Pokemon mons[MAX_FUSION_PARTNERS + 1], partner, restored;
    u32 i;

    ClearFusionPartners();
    CreateRandomMonWithIVs(&partner, SPECIES_ILLUMISE, 50, 0);
    for (i = 0; i < MAX_FUSION_PARTNERS; i++)
    {
        CreateRandomMonWithIVs(&mons[i], SPECIES_VOLBEAT, 50, 0);
        EXPECT(StoreFusionPartner(&mons[i], &partner, SPECIES_FIREFLY_DUO));
        EXPECT_EQ(GetMonData(&mons[i], MON_DATA_FUSION_PARTNER_SLOT), i + 1);
    }
    CreateRandomMonWithIVs(&mons[i], SPECIES_VOLBEAT, 50, 0);
    EXPECT(!HasFreeFusionPartnerSlot());
    EXPECT(!StoreFusionPartner(&mons[i], &partner, SPECIES_FIREFLY_DUO));
    EXPECT_EQ(GetMonData(&mons[i], MON_DATA_FUSION_PARTNER_SLOT), 0);

    // Unfusing frees that slot for the next pair
    EXPECT(TakeFusionPartner(&mons[2], SPECIES_VOLBEAT, &restored));
    EXPECT(StoreFusionPartner(&mons[i], &partner, SPECIES_FIREFLY_DUO));
    EXPECT_EQ(GetMonData(&mons[i], MON_DATA_FUSION_PARTNER_SLOT), 3);
}

TEST("A fusion without a stored partner can't be unfused")
{
    struct Pokemon mon, restored;
    enum Species duo = SPECIES_FIREFLY_DUO;

    ClearFusionPartners();
    CreateRandomMonWithIVs(&mon, duo, 50, 0);
    EXPECT(!TakeFusionPartner(&mon, SPECIES_ILLUMISE, &restored));
}
