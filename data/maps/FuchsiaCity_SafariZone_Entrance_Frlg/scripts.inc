FuchsiaCity_SafariZone_Entrance_Frlg_MapScripts::
# 2 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FuchsiaCity_SafariZone_Entrance_Frlg_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

FuchsiaCity_SafariZone_Entrance_Frlg_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 3 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	map_script_2 VAR_SAFARI_WARP_STATE, SAFARI_WARP_MANUAL_EXIT, FuchsiaCity_SafariZone_Entrance_EventScript_ExitEarly
# 4 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	map_script_2 VAR_SAFARI_WARP_STATE, SAFARI_WARP_NO_BALLS, FuchsiaCity_SafariZone_Entrance_EventScript_ExitWarpIn
# 5 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	map_script_2 VAR_SAFARI_WARP_STATE, SAFARI_WARP_NO_STEPS, FuchsiaCity_SafariZone_Entrance_EventScript_ExitWarpIn
# 6 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	map_script_2 VAR_SAFARI_WARP_STATE, SAFARI_WARP_NO_BALLS_MID_BATTLE, FuchsiaCity_SafariZone_Entrance_EventScript_ExitWalkIn
# 7 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	map_script_2 VAR_SAFARI_WARP_STATE, SAFARI_WARP_RETIRING, FuchsiaCity_SafariZone_Entrance_EventScript_ExitWarpIn
# 8 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	map_script_2 VAR_SAFARI_WARP_STATE, SAFARI_WARP_WHITEOUT, FuchsiaCity_SafariZone_Entrance_EventScript_ExitWarpIn
	.2byte 0


FuchsiaCity_SafariZone_Entrance_EventScript_ExitWalkIn::
# 14 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	lockall
# 15 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	textcolor NPC_TEXT_COLOR_MALE
# 16 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	applymovement LOCALID_PLAYER, FuchsiaCity_SafariZone_Entrance_EventScript_ExitWalkIn_Movement_0
# 17 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	waitmovement 0
# 18 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	msgbox FuchsiaCity_SafariZone_Entrance_Text_CatchFairShareComeAgain
# 19 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	goto FuchsiaCity_SafariZone_Entrance_EventScript_ExitEnd
	end


FuchsiaCity_SafariZone_Entrance_EventScript_ExitWarpIn::
# 25 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	lockall
# 26 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	textcolor NPC_TEXT_COLOR_MALE
# 27 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	msgbox FuchsiaCity_SafariZone_Entrance_Text_CatchFairShareComeAgain
# 28 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	goto FuchsiaCity_SafariZone_Entrance_EventScript_ExitEnd
	end


FuchsiaCity_SafariZone_Entrance_EventScript_ExitEarly::
# 34 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	lockall
# 35 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	textcolor NPC_TEXT_COLOR_MALE
# 36 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	msgbox FuchsiaCity_SafariZone_Entrance_Text_GoingToLeaveSafariZoneEarly, MSGBOX_YESNO
# 37 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq FuchsiaCity_SafariZone_Entrance_EventScript_ExitEarly_2
# 46 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	msgbox FuchsiaCity_SafariZone_Entrance_Text_PleaseReturnSafariBalls
# 47 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	safari_exitnowarp
# 48 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	goto FuchsiaCity_SafariZone_Entrance_EventScript_ExitEnd
	end

FuchsiaCity_SafariZone_Entrance_EventScript_ExitEarly_2:
# 38 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	msgbox FuchsiaCity_SafariZone_Entrance_Text_GoodLuck
# 39 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	closemessage
# 40 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
# 41 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	waitmovement 0
# 42 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	warp MAP_SAFARI_ZONE_CENTER, 26, 30
# 43 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	waitstate
	end


FuchsiaCity_SafariZone_Entrance_EventScript_ExitEnd::
# 53 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	closemessage
# 54 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	applymovement LOCALID_PLAYER, FuchsiaCity_SafariZone_Entrance_EventScript_ExitEnd_Movement_0
# 55 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	waitmovement 0
# 56 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	setvar VAR_SAFARI_WARP_STATE, 0
# 57 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	releaseall
	end


FuchsiaCity_SafariZone_Entrance_EventScript_EntryTriggerMid::
# 62 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	lockall
# 63 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	setvar VAR_TEMP_2, 0
# 64 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	goto FuchsiaCity_SafariZone_Entrance_EventScript_AskEnterSafariZone
	end


FuchsiaCity_SafariZone_Entrance_EventScript_EntryTriggerRight::
# 69 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	lockall
# 70 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	setvar VAR_TEMP_2, 1
# 71 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	goto FuchsiaCity_SafariZone_Entrance_EventScript_AskEnterSafariZone
	end


FuchsiaCity_SafariZone_Entrance_EventScript_EntryTriggerLeft::
# 76 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	lockall
# 77 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	setvar VAR_TEMP_2, 2
# 78 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	goto FuchsiaCity_SafariZone_Entrance_EventScript_AskEnterSafariZone
	end


FuchsiaCity_SafariZone_Entrance_EventScript_AskEnterSafariZone::
# 83 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	textcolor NPC_TEXT_COLOR_MALE
# 84 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	msgbox FuchsiaCity_SafariZone_Entrance_Text_WelcomeToSafariZone
# 85 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_StepFasterRight
# 86 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	waitmovement 0
# 87 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	showmoneybox 0, 0
# 88 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	msgbox FuchsiaCity_SafariZone_Entrance_Text_PlaySafariGameFor500, MSGBOX_YESNO
# 89 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq FuchsiaCity_SafariZone_Entrance_EventScript_AskEnterSafariZone_2
FuchsiaCity_SafariZone_Entrance_EventScript_AskEnterSafariZone_1:
# 92 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	msgbox FuchsiaCity_SafariZone_Entrance_Text_OkayPleaseComeAgain
# 93 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	goto FuchsiaCity_SafariZone_Entrance_EventScript_ForcePlayerBack
	end

FuchsiaCity_SafariZone_Entrance_EventScript_AskEnterSafariZone_2:
# 90 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	goto FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone
	goto FuchsiaCity_SafariZone_Entrance_EventScript_AskEnterSafariZone_1


FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone::
# 98 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	getpartysize
# 99 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	compare VAR_RESULT, PARTY_SIZE
	goto_if_eq FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_5
FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_4:
	checkmoney 500
# 0 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_3
FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_1:
# 107 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	removemoney 500
# 108 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	updatemoneybox
# 109 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	msgbox FuchsiaCity_SafariZone_Entrance_Text_ThatllBe500WeOnlyUseSpecialBalls
# 110 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	textcolor NPC_TEXT_COLOR_NEUTRAL
# 111 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	playfanfare MUS_LEVEL_UP
# 112 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	message FuchsiaCity_SafariZone_Entrance_Text_PlayerReceived30SafariBalls
# 113 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	waitfanfare
# 114 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	call EventScript_RestorePrevTextColor
# 115 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	msgbox FuchsiaCity_SafariZone_Entrance_Text_CallYouOnPAWhenYouRunOut
# 116 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	closemessage
# 117 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	hidemoneybox
# 118 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	switch VAR_TEMP_2
# 119 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	case 0, FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_10
# 120 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	case 1, FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_11
# 121 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	case 2, FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_12
FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_8:
# 123 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	waitmovement 0
# 124 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	safari_enter SAFARI_EVENT_KANTO
# 125 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	warp MAP_SAFARI_ZONE_CENTER, 255, 26, 30
# 126 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	waitstate
	end

FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_2:
# 100 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	msgbox Route121_SafariZoneEntrance_Text_PCIsFull
# 101 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	goto FuchsiaCity_SafariZone_Entrance_EventScript_ForcePlayerBack
	goto FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_1

FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_3:
# 104 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	msgbox FuchsiaCity_SafariZone_Entrance_Text_OopsNotEnoughMoney
# 105 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	goto FuchsiaCity_SafariZone_Entrance_EventScript_ForcePlayerBack
	goto FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_1

FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_5:
	specialvar VAR_RESULT, ScriptCheckFreePokemonStorageSpace
# 0 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_2
	goto FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_4

FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_10:
# 119 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	applymovement LOCALID_PLAYER, FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_Movement_0
	goto FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_8

FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_11:
# 120 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	applymovement LOCALID_PLAYER, FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_Movement_1
	goto FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_8

FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_12:
# 121 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	applymovement LOCALID_PLAYER, FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_Movement_2
	goto FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_8


FuchsiaCity_SafariZone_Entrance_EventScript_ForcePlayerBack::
# 131 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	closemessage
# 132 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	hidemoneybox
# 133 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
# 134 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	waitmovement 0
# 135 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	releaseall
	end


FuchsiaCity_SafariZone_Entrance_EventScript_InfoAttendant::
# 140 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	lock_faceplayer
# 141 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	msgbox FuchsiaCity_SafariZone_Entrance_Text_FirstTimeAtSafariZone, MSGBOX_YESNO
# 142 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq FuchsiaCity_SafariZone_Entrance_EventScript_InfoAttendant_2
# 146 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	msgbox FuchsiaCity_SafariZone_Entrance_Text_SorryYoureARegularHere
	release_end

FuchsiaCity_SafariZone_Entrance_EventScript_InfoAttendant_2:
# 143 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	msgbox FuchsiaCity_SafariZone_Entrance_Text_ExplainSafariZone
	release_end


# 16 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
FuchsiaCity_SafariZone_Entrance_EventScript_ExitWalkIn_Movement_0:
# 16 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	walk_down
# 16 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	delay_8
	step_end

# 54 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
FuchsiaCity_SafariZone_Entrance_EventScript_ExitEnd_Movement_0:
# 54 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	walk_down
# 54 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	walk_down
	step_end

# 119 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_Movement_0:
# 119 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	walk_up
# 119 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	walk_up
	step_end

# 120 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_Movement_1:
# 120 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	walk_up
# 120 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	walk_left
# 120 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	walk_up
	step_end

# 121 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
FuchsiaCity_SafariZone_Entrance_EventScript_TryEnterSafariZone_Movement_2:
# 121 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	walk_up
# 121 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	walk_right
# 121 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	walk_up
	step_end

FuchsiaCity_SafariZone_Entrance_Text_WelcomeToSafariZone::
# 150 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	.string "Welcome to the SAFARI ZONE!$"

FuchsiaCity_SafariZone_Entrance_Text_PlaySafariGameFor500::
# 154 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	.string "For just ¥500, you can play the\n"
	.string "SAFARI GAME.\p"
	.string "You can roam the wide-open safari\n"
	.string "and catch what you like.\p"
	.string "Would you like to play?$"

FuchsiaCity_SafariZone_Entrance_Text_ThatllBe500WeOnlyUseSpecialBalls::
# 164 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	.string "That'll be ¥500, please!\p"
	.string "We only use a special kind of \n"
	.string "POKé BALLS here.$"

FuchsiaCity_SafariZone_Entrance_Text_PlayerReceived30SafariBalls::
# 171 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	.string "{PLAYER} received 30 SAFARI BALLS\n"
	.string "from the attendant.$"

FuchsiaCity_SafariZone_Entrance_Text_CallYouOnPAWhenYouRunOut::
# 176 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	.string "We'll call you on the PA when you\n"
	.string "run out of time or SAFARI BALLS.\p"
	.string "Well, I'll wish you the best of\n"
	.string "luck!$"

FuchsiaCity_SafariZone_Entrance_Text_OkayPleaseComeAgain::
# 184 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	.string "Okay.\n"
	.string "Please come again!$"

FuchsiaCity_SafariZone_Entrance_Text_OopsNotEnoughMoney::
# 189 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	.string "Oops!\n"
	.string "Not enough money!$"

FuchsiaCity_SafariZone_Entrance_Text_GoingToLeaveSafariZoneEarly::
# 194 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	.string "Are you going to leave the\n"
	.string "SAFARI ZONE early?$"

FuchsiaCity_SafariZone_Entrance_Text_PleaseReturnSafariBalls::
# 199 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	.string "Please return any SAFARI BALLS\n"
	.string "you may have left.$"

FuchsiaCity_SafariZone_Entrance_Text_GoodLuck::
# 204 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	.string "Good luck!$"

FuchsiaCity_SafariZone_Entrance_Text_CatchFairShareComeAgain::
# 208 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	.string "Did you catch your fair share?\n"
	.string "Come again!$"

FuchsiaCity_SafariZone_Entrance_Text_FirstTimeAtSafariZone::
# 213 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	.string "Hi! Is it your first time here at\n"
	.string "the SAFARI ZONE?$"

FuchsiaCity_SafariZone_Entrance_Text_ExplainSafariZone::
# 218 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	.string "The SAFARI ZONE actually has\n"
	.string "four zones in it.\p"
	.string "Each zone has different kinds of\n"
	.string "POKéMON, even some rare ones.\p"
	.string "Use the supplied SAFARI BALLS to\n"
	.string "catch them.\p"
	.string "You can also throw BAIT or ROCKS\n"
	.string "besides the SAFARI BALLS.\p"
	.string "If you throw BAIT, the POKéMON\n"
	.string "becomes less likely to flee, but\l"
	.string "harder to catch.\p"
	.string "If you throw ROCKS, the POKéMON\n"
	.string "becomes more likely to flee, but\l"
	.string "easier to catch.\p"
	.string "When you run out of time or SAFARI\n"
	.string "BALLS, it's game over for you!$"

FuchsiaCity_SafariZone_Entrance_Text_SorryYoureARegularHere::
# 243 "data/maps/FuchsiaCity_SafariZone_Entrance_Frlg/scripts.pory"
	.string "Sorry, you're a regular here!$"
