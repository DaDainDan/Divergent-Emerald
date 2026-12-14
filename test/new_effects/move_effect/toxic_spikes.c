#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Toxic Spikes poisons with 1 counter per layer")
{
    s16 damage;
    u32 layers, j;
    PARAMETRIZE { layers = 1; }
    PARAMETRIZE { layers = 2; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_WYNAUT) { Ability(ABILITY_KEEN_EYE); MaxHP(160); HP(160); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_TOXIC_SPIKES, MOVE_CELEBRATE); }
    } WHEN {
        for (j = 0; j < layers; j++)
            TURN { MOVE(opponent, MOVE_TOXIC_SPIKES); MOVE(player, MOVE_CELEBRATE); }
        TURN { SWITCH(player, 1); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        if (layers == 2)
            MESSAGE("Wynaut was badly poisoned!");
        else
            MESSAGE("Wynaut was poisoned!");
        HP_BAR(player, captureDamage: &damage);
    } THEN {
        EXPECT_EQ(damage, 10 * layers);
    }
}
