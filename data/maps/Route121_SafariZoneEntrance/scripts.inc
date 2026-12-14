Route121_SafariZoneEntrance_MapScripts::
# 2 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route121_SafariZoneEntrance_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

Route121_SafariZoneEntrance_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 3 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	map_script_2 VAR_SAFARI_WARP_STATE, SAFARI_WARP_NO_STEPS, Route121_SafariZoneEntrance_EventScript_ExitSafariZone
# 4 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	map_script_2 VAR_SAFARI_WARP_STATE, SAFARI_WARP_NO_BALLS, Route121_SafariZoneEntrance_EventScript_ExitSafariZone
# 5 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	map_script_2 VAR_SAFARI_WARP_STATE, SAFARI_WARP_NO_BALLS_MID_BATTLE, Route121_SafariZoneEntrance_EventScript_ExitSafariZone
# 6 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	map_script_2 VAR_SAFARI_WARP_STATE, SAFARI_WARP_RETIRING, Route121_SafariZoneEntrance_EventScript_ExitSafariZone
# 7 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	map_script_2 VAR_SAFARI_WARP_STATE, SAFARI_WARP_WHITEOUT, Route121_SafariZoneEntrance_EventScript_ExitSafariZone
	.2byte 0


Route121_SafariZoneEntrance_EventScript_ExitSafariZone::
# 12 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	lockall
# 13 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	applymovement LOCALID_PLAYER, Route121_SafariZoneEntrance_EventScript_ExitSafariZone_Movement_0
# 14 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	waitmovement 0
# 15 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	setvar VAR_SAFARI_WARP_STATE, 0
# 16 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	releaseall
	end


Route121_SafariZoneEntrance_EventScript_WelcomeAttendant::
# 21 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	msgbox Route121_SafariZoneEntrance_Text_WelcomeToSafariZone, MSGBOX_NPC
	end


Route121_SafariZoneEntrance_EventScript_InfoAttendant::
# 26 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	lock_faceplayer
# 27 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	msgbox Route121_SafariZoneEntrance_Text_WelcomeFirstTime, MSGBOX_YESNO
# 28 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq Route121_SafariZoneEntrance_EventScript_InfoAttendant_2
# 32 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	msgbox Route121_SafariZoneEntrance_Text_ComeInAndEnjoy, MSGBOX_DEFAULT
	release_end

Route121_SafariZoneEntrance_EventScript_InfoAttendant_2:
# 29 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	msgbox Route121_SafariZoneEntrance_Text_FirstTimeInfo, MSGBOX_DEFAULT
	release_end


Route121_SafariZoneEntrance_EventScript_EntranceCounterTrigger::
# 37 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	lockall
# 38 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_StepFasterUp
# 39 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	waitmovement 0
# 40 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	showmoneybox 0, 0
# 41 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	msgbox Route121_SafariZoneEntrance_Text_WouldYouLikeToPlay, MSGBOX_YESNO
# 42 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq Route121_SafariZoneEntrance_EventScript_EntranceCounterTrigger_2
Route121_SafariZoneEntrance_EventScript_EntranceCounterTrigger_1:
# 45 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	msgbox Route121_SafariZoneEntrance_Text_PlayAnotherTime, MSGBOX_DEFAULT
# 46 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	goto Route121_SafariZoneEntrance_EventScript_MovePlayerBackFromCounter
	end

Route121_SafariZoneEntrance_EventScript_EntranceCounterTrigger_2:
# 43 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	goto Route121_SafariZoneEntrance_EventScript_TryEnterSafariZone
	goto Route121_SafariZoneEntrance_EventScript_EntranceCounterTrigger_1


Route121_SafariZoneEntrance_EventScript_TryEnterSafariZone::
	checkitem ITEM_POKEBLOCK_CASE
# 0 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq Route121_SafariZoneEntrance_EventScript_TryEnterSafariZone_2
Route121_SafariZoneEntrance_EventScript_TryEnterSafariZone_1:
	getpartysize
# 0 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	compare VAR_RESULT, PARTY_SIZE
	goto_if_eq Route121_SafariZoneEntrance_EventScript_TryEnterSafariZone_6
Route121_SafariZoneEntrance_EventScript_TryEnterSafariZone_4:
	checkmoney 500
# 0 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq Route121_SafariZoneEntrance_EventScript_TryEnterSafariZone_10
Route121_SafariZoneEntrance_EventScript_TryEnterSafariZone_9:
# 63 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	playse SE_SHOP
# 64 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	msgbox Route121_SafariZoneEntrance_Text_ThatWillBe500Please, MSGBOX_DEFAULT
# 65 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	removemoney 500
# 66 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	updatemoneybox
# 67 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	msgbox Route121_SafariZoneEntrance_Text_HereAreYourSafariBalls, MSGBOX_DEFAULT
# 68 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 69 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	message Route121_SafariZoneEntrance_Text_Received30SafariBalls
# 70 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	waitfanfare
# 71 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	msgbox Route121_SafariZoneEntrance_Text_PleaseEnjoyYourself, MSGBOX_DEFAULT
# 72 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	closemessage
# 73 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	hidemoneybox
# 74 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	applymovement LOCALID_PLAYER, Route121_SafariZoneEntrance_EventScript_TryEnterSafariZone_Movement_0
# 75 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	waitmovement 0
# 76 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	safari_enter SAFARI_EVENT_HOENN
# 77 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	clearflag FLAG_GOOD_LUCK_SAFARI_ZONE
# 78 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	warp MAP_SAFARI_ZONE_SOUTH, 32, 33
# 79 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	waitstate
	end

Route121_SafariZoneEntrance_EventScript_TryEnterSafariZone_2:
# 52 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	msgbox Route121_SafariZoneEntrance_Text_YouNeedPokeblockCase, MSGBOX_DEFAULT
# 53 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	goto Route121_SafariZoneEntrance_EventScript_MovePlayerBackFromCounter
	goto Route121_SafariZoneEntrance_EventScript_TryEnterSafariZone_1

Route121_SafariZoneEntrance_EventScript_TryEnterSafariZone_5:
# 56 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	msgbox Route121_SafariZoneEntrance_Text_PCIsFull, MSGBOX_DEFAULT
# 57 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	goto Route121_SafariZoneEntrance_EventScript_MovePlayerBackFromCounter
	goto Route121_SafariZoneEntrance_EventScript_TryEnterSafariZone_4

Route121_SafariZoneEntrance_EventScript_TryEnterSafariZone_6:
	specialvar VAR_RESULT, ScriptCheckFreePokemonStorageSpace
# 0 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq Route121_SafariZoneEntrance_EventScript_TryEnterSafariZone_5
	goto Route121_SafariZoneEntrance_EventScript_TryEnterSafariZone_4

Route121_SafariZoneEntrance_EventScript_TryEnterSafariZone_10:
# 60 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	msgbox Route121_SafariZoneEntrance_Text_NotEnoughMoney, MSGBOX_DEFAULT
# 61 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	goto Route121_SafariZoneEntrance_EventScript_MovePlayerBackFromCounter
	goto Route121_SafariZoneEntrance_EventScript_TryEnterSafariZone_9


Route121_SafariZoneEntrance_EventScript_MovePlayerBackFromCounter::
# 84 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	closemessage
# 85 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	hidemoneybox
# 86 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkRight
# 87 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	waitmovement 0
# 88 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	releaseall
	end


Route121_SafariZoneEntrance_EventScript_TrainerTipSign::
# 93 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	msgbox Route121_SafariZoneEntrance_Text_TrainerTip, MSGBOX_SIGN
	end


Route121_SafariZoneEntrance_EventScript_AlreadyReceivedMoomooMilk::
# 98 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	showmoneybox 0, 0
# 99 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	msgbox Route121_SafariZoneEntrance_Text_WantToBuyMoomooMilk, MSGBOX_YESNO
# 100 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq Route121_SafariZoneEntrance_EventScript_AlreadyReceivedMoomooMilk_2
Route121_SafariZoneEntrance_EventScript_AlreadyReceivedMoomooMilk_1:
# 103 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	msgbox Route121_SafariZoneEntrance_Text_ThatsTooBad, MSGBOX_DEFAULT
# 104 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	hidemoneybox
	release_end

Route121_SafariZoneEntrance_EventScript_AlreadyReceivedMoomooMilk_2:
# 101 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	goto Route121_SafariZoneEntrance_EventScript_BuyMoomooMilk
	goto Route121_SafariZoneEntrance_EventScript_AlreadyReceivedMoomooMilk_1


# 108 "data/maps/Route121_SafariZoneEntrance/scripts.pory"

# 109 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
Route121_SafariZoneEntrance_EventScript_BuyMoomooMilk::
# 110 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	checkmoney 1100
# 111 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	goto_if_eq VAR_RESULT, FALSE, Route121_SafariZoneEntrance_EventScript_NoMoneyForMilk
# 112 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	checkitemspace ITEM_MOOMOO_MILK
# 113 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	goto_if_eq VAR_RESULT, FALSE, Route121_SafariZoneEntrance_EventScript_NotEnoughSpace
# 114 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	msgbox Route121_SafariZoneEntrance_Text_HereYouGo, MSGBOX_DEFAULT
# 115 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	removemoney 1100
# 116 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	updatemoneybox
# 117 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
.if OW_SHOW_ITEM_DESCRIPTIONS != OW_ITEM_DESCRIPTIONS_OFF
# 118 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	hidemoneybox
# 119 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	giveitem ITEM_MOOMOO_MILK
# 120 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
.else
# 121 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	giveitem ITEM_MOOMOO_MILK
# 122 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	hidemoneybox
# 123 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
.endif
# 124 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	release_end

Route121_SafariZoneEntrance_EventScript_NoMoneyForMilk::
# 128 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	msgbox Route121_SafariZoneEntrance_Text_NoMoneyForMilk, MSGBOX_DEFAULT
# 129 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	hidemoneybox
	release_end


Route121_SafariZoneEntrance_EventScript_NotEnoughSpace::
# 134 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
# 135 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	hidemoneybox
	release_end


# 13 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
Route121_SafariZoneEntrance_EventScript_ExitSafariZone_Movement_0:
# 13 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	walk_up
# 13 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	walk_right
# 13 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	walk_right
# 13 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	walk_right
# 13 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	walk_right
# 13 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	walk_right
# 13 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	walk_right
# 13 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	walk_right
	step_end

# 74 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
Route121_SafariZoneEntrance_EventScript_TryEnterSafariZone_Movement_0:
# 74 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	walk_left
# 74 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	walk_left
# 74 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	walk_left
# 74 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	walk_left
# 74 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	walk_left
# 74 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	walk_left
# 74 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	walk_down
# 74 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	delay_16
	step_end

Route121_SafariZoneEntrance_Text_WantToBuyMoomooMilk::
# 139 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	.string "Want to buy some MOOMOO MILK?\n"
	.string "POKéMON love it!\p"
	.string "Just ¥1100 a bottle!\n"
	.string "Buy some!$"

Route121_SafariZoneEntrance_Text_HereYouGo::
# 147 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	.string "Here you go!$"

Route121_SafariZoneEntrance_Text_NoMoneyForMilk::
# 151 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	.string "You don't have the money.$"

Route121_SafariZoneEntrance_Text_ThatsTooBad::
# 155 "data/maps/Route121_SafariZoneEntrance/scripts.pory"
	.string "No?\n"
	.string "That's too bad.$"
