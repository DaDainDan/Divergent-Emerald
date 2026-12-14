#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Moon Presence stops activating once the user's Sp. Atk is maxed")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_MOON_PRESENCE); Moves(MOVE_MOONBLAST); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(999); HP(999); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_MOONBLAST); }
        TURN { MOVE(player, MOVE_MOONBLAST); }
        TURN { MOVE(player, MOVE_MOONBLAST); }
        TURN { MOVE(player, MOVE_MOONBLAST); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_MOON_PRESENCE);
        ABILITY_POPUP(player, ABILITY_MOON_PRESENCE);
        ABILITY_POPUP(player, ABILITY_MOON_PRESENCE);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_MOONBLAST, player);
        NOT ABILITY_POPUP(player, ABILITY_MOON_PRESENCE);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPATK], MAX_STAT_STAGE);
    }
}
