VerdanturfTown_MapScripts::
# 2 "data/maps/VerdanturfTown/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, VerdanturfTown_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

VerdanturfTown_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/VerdanturfTown/scripts.pory"
	setflag FLAG_VISITED_VERDANTURF_TOWN
# 4 "data/maps/VerdanturfTown/scripts.pory"
	setvar VAR_CONTEST_HALL_STATE, 0
	end


VerdanturfTown_EventScript_Twin::
# 10 "data/maps/VerdanturfTown/scripts.pory"
	lock_faceplayer
# 11 "data/maps/VerdanturfTown/scripts.pory"
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, VerdanturfTown_EventScript_Twin_2
# 14 "data/maps/VerdanturfTown/scripts.pory"
	msgbox VerdanturfTown_Text_ManTryingToDigTunnel, MSGBOX_DEFAULT
VerdanturfTown_EventScript_Twin_1:
# 16 "data/maps/VerdanturfTown/scripts.pory"
	applymovement LOCALID_VERDANTURF_TWIN, Common_Movement_FaceOriginalDirection
# 17 "data/maps/VerdanturfTown/scripts.pory"
	waitmovement 0
	release_end

VerdanturfTown_EventScript_Twin_2:
# 12 "data/maps/VerdanturfTown/scripts.pory"
	msgbox VerdanturfTown_Text_ManDugTunnelForLove, MSGBOX_DEFAULT
	goto VerdanturfTown_EventScript_Twin_1


VerdanturfTown_EventScript_Man::
# 22 "data/maps/VerdanturfTown/scripts.pory"
	msgbox VerdanturfTown_Text_AirCleanHere, MSGBOX_NPC
	end


VerdanturfTown_EventScript_Girl::
# 27 "data/maps/VerdanturfTown/scripts.pory"
	lock_faceplayer
	specialvar VAR_RESULT, HasVolbeatAndIllumiseWithNoFlowers
# 0 "data/maps/VerdanturfTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq VerdanturfTown_EventScript_Girl_2
# 39 "data/maps/VerdanturfTown/scripts.pory"
	msgbox VerdanturfTown_Text_LoveVerdanturf, MSGBOX_DEFAULT
	release_end

VerdanturfTown_EventScript_Girl_2:
# 29 "data/maps/VerdanturfTown/scripts.pory"
	playse SE_PIN
# 30 "data/maps/VerdanturfTown/scripts.pory"
	applymovement VAR_LAST_TALKED, Common_Movement_ExclamationMark
# 31 "data/maps/VerdanturfTown/scripts.pory"
	waitmovement 0
# 32 "data/maps/VerdanturfTown/scripts.pory"
	applymovement VAR_LAST_TALKED, Common_Movement_Delay48
# 33 "data/maps/VerdanturfTown/scripts.pory"
	waitmovement 0
# 34 "data/maps/VerdanturfTown/scripts.pory"
	msgbox VerdanturfTown_EventScript_Girl_Text_0, MSGBOX_DEFAULT
# 35 "data/maps/VerdanturfTown/scripts.pory"
	giveitem ITEM_FIRE_FLOWER
# 36 "data/maps/VerdanturfTown/scripts.pory"
	giveitem ITEM_FRAGRANT_FLOWER
	release_end


VerdanturfTown_EventScript_Camper::
# 44 "data/maps/VerdanturfTown/scripts.pory"
	msgbox VerdanturfTown_Text_MakeBattleTentDebut, MSGBOX_NPC
	end


VerdanturfTown_EventScript_Boy::
# 49 "data/maps/VerdanturfTown/scripts.pory"
	lock_faceplayer
# 50 "data/maps/VerdanturfTown/scripts.pory"
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, VerdanturfTown_EventScript_Boy_2
# 53 "data/maps/VerdanturfTown/scripts.pory"
	msgbox VerdanturfTown_Text_GuyTryingToBustThroughCave, MSGBOX_DEFAULT
VerdanturfTown_EventScript_Boy_1:
	release_end

VerdanturfTown_EventScript_Boy_2:
# 51 "data/maps/VerdanturfTown/scripts.pory"
	msgbox VerdanturfTown_Text_EasyToGetToRustboroNow, MSGBOX_DEFAULT
	goto VerdanturfTown_EventScript_Boy_1


VerdanturfTown_EventScript_TownSign::
# 59 "data/maps/VerdanturfTown/scripts.pory"
	msgbox VerdanturfTown_Text_TownSign, MSGBOX_SIGN
	end


VerdanturfTown_EventScript_WandasHouseSign::
# 64 "data/maps/VerdanturfTown/scripts.pory"
	msgbox VerdanturfTown_Text_WandasHouse, MSGBOX_SIGN
	end


VerdanturfTown_EventScript_BattleTentSign::
# 69 "data/maps/VerdanturfTown/scripts.pory"
	msgbox VerdanturfTown_Text_BattleTentSign, MSGBOX_SIGN
	end


VerdanturfTown_EventScript_RusturfTunnelSign::
# 74 "data/maps/VerdanturfTown/scripts.pory"
	msgbox VerdanturfTown_Text_RusturfTunnelSign, MSGBOX_SIGN
	end


VerdanturfTown_EventScript_Girl_Text_0:
# 34 "data/maps/VerdanturfTown/scripts.pory"
	.string "…$"

VerdanturfTown_Text_ManTryingToDigTunnel::
# 78 "data/maps/VerdanturfTown/scripts.pory"
	.string "My papa told me.\p"
	.string "He says this tunnel is full of\n"
	.string "timid POKéMON.\p"
	.string "They get all scared of loud noise and\n"
	.string "make a big uproar.\p"
	.string "So they had to stop the big tunnel\n"
	.string "project.\p"
	.string "But there's one man. He's trying to dig\n"
	.string "the tunnel by himself!$"

VerdanturfTown_Text_ManDugTunnelForLove::
# 94 "data/maps/VerdanturfTown/scripts.pory"
	.string "There was a man who dug a tunnel for\n"
	.string "a lady he loved.\p"
	.string "I don't really get it, but hey!$"

VerdanturfTown_Text_AirCleanHere::
# 101 "data/maps/VerdanturfTown/scripts.pory"
	.string "The way the winds blow, volcanic ash\n"
	.string "is never blown in this direction.\p"
	.string "The air is clean and delicious here.\n"
	.string "Living here should do wonders for even\l"
	.string "frail and sickly people.$"

VerdanturfTown_Text_LoveVerdanturf::
# 110 "data/maps/VerdanturfTown/scripts.pory"
	.string "I love living in Verdanturf!\p"
	.string "The grass is so green here, and the\n"
	.string "flowers are so beautiful!\p"
	.string "It's an almost magical place.$"

VerdanturfTown_Text_MakeBattleTentDebut::
# 119 "data/maps/VerdanturfTown/scripts.pory"
	.string "My POKéMON and I, we've been riding\n"
	.string "a hot winning streak.\p"
	.string "So I decided to make my BATTLE TENT\n"
	.string "debut in this town.$"

VerdanturfTown_Text_GuyTryingToBustThroughCave::
# 127 "data/maps/VerdanturfTown/scripts.pory"
	.string "Did you see the cave next to the\n"
	.string "POKéMON MART?\p"
	.string "There's a guy in there who's trying to\n"
	.string "bust up boulders so he can bust out\l"
	.string "through to the other side.\p"
	.string "It'd be great if we could go through…\n"
	.string "It'll make it easy to visit RUSTBORO.$"

VerdanturfTown_Text_EasyToGetToRustboroNow::
# 139 "data/maps/VerdanturfTown/scripts.pory"
	.string "That cave next to the POKéMON MART\n"
	.string "is now a tunnel to the other side.\p"
	.string "It's great--it's easy to go shop for\n"
	.string "new DEVON products in RUSTBORO now.$"

VerdanturfTown_Text_TownSign::
# 147 "data/maps/VerdanturfTown/scripts.pory"
	.string "VERDANTURF TOWN\p"
	.string "“The windswept highlands with the\n"
	.string "sweet fragrance of grass.”$"

VerdanturfTown_Text_WandasHouse::
# 154 "data/maps/VerdanturfTown/scripts.pory"
	.string "WANDA'S HOUSE$"

VerdanturfTown_Text_BattleTentSign::
# 158 "data/maps/VerdanturfTown/scripts.pory"
	.string "BATTLE TENT VERDANTURF SITE\n"
	.string "“Feast Your Eyes on Battles!”$"

VerdanturfTown_Text_RusturfTunnelSign::
# 163 "data/maps/VerdanturfTown/scripts.pory"
	.string "RUSTURF TUNNEL\n"
	.string "“Linking RUSTBORO and VERDANTURF\p"
	.string "“The tunnel project has been\n"
	.string "canceled.”$"
