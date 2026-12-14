FallarborTown_BattleTentLobby_MapScripts::
# 2 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FallarborTown_BattleTentLobby_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
# 12 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, FallarborTown_BattleTentLobby_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
	.byte 0

FallarborTown_BattleTentLobby_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 3 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, 0, FallarborTown_BattleTentLobby_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE_0
# 7 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_SAVING, FallarborTown_BattleTentLobby_EventScript_QuitWithoutSaving
# 8 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_PAUSED, FallarborTown_BattleTentLobby_EventScript_ResumeChallenge
# 9 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_WON, FallarborTown_BattleTentLobby_EventScript_WonChallenge
# 10 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_LOST, FallarborTown_BattleTentLobby_EventScript_LostChallenge
	.2byte 0

FallarborTown_BattleTentLobby_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE_0:
# 4 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	frontier_getstatus
	end

FallarborTown_BattleTentLobby_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 13 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	map_script_2 VAR_TEMP_1, 0, FallarborTown_BattleTentLobby_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE_0
	.2byte 0

FallarborTown_BattleTentLobby_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE_0:
# 14 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	setvar VAR_TEMP_1, 1
# 15 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_NORTH
	end


FallarborTown_BattleTentLobby_EventScript_QuitWithoutSaving::
# 22 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	lockall
# 23 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_DidntSaveBeforeQuitting, MSGBOX_DEFAULT
# 24 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	closemessage
# 25 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	frontier_set FRONTIER_DATA_CHALLENGE_STATUS, 0
# 26 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	setvar VAR_TEMP_CHALLENGE_STATUS, 255
# 27 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	frontier_set FRONTIER_DATA_LVL_MODE, FRONTIER_LVL_50
# 28 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	releaseall
	end


FallarborTown_BattleTentLobby_EventScript_WonChallenge::
# 33 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	lockall
# 34 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_BeatThreeTrainers, MSGBOX_DEFAULT
# 35 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	message FallarborTown_BattleTentLobby_Text_WaitWhileSaveGame
# 36 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	waitmessage
# 37 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	fallarbortent_setrandomprize
# 38 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	frontier_set FRONTIER_DATA_LVL_MODE, FRONTIER_LVL_50
# 39 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	fallarbortent_save 0
# 40 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	playse SE_SAVE
# 41 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	waitse
# 42 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	goto FallarborTown_BattleTentLobby_EventScript_GivePrize
	return


FallarborTown_BattleTentLobby_EventScript_GivePrize::
# 46 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_PresentYouWithPrize, MSGBOX_DEFAULT
# 47 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	fallarbortent_giveprize
# 48 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq FallarborTown_BattleTentLobby_EventScript_GivePrize_2
# 52 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	frontier_set FRONTIER_DATA_CHALLENGE_STATUS, 0
# 53 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	message FallarborTown_BattleTentLobby_Text_ReceivedPrize
# 54 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	waitmessage
# 55 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 56 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	waitfanfare
# 57 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_AwaitAnotherChallenge2, MSGBOX_DEFAULT
FallarborTown_BattleTentLobby_EventScript_GivePrize_1:
# 59 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	closemessage
# 60 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	setvar VAR_TEMP_CHALLENGE_STATUS, 255
# 61 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	releaseall
	end

FallarborTown_BattleTentLobby_EventScript_GivePrize_2:
# 49 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_BagFullReturnForPrize, MSGBOX_DEFAULT
# 50 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	waitmessage
	goto FallarborTown_BattleTentLobby_EventScript_GivePrize_1


FallarborTown_BattleTentLobby_EventScript_LostChallenge::
# 66 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	lockall
# 67 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	message FallarborTown_BattleTentLobby_Text_ThankYouWaitWhileSaving
# 68 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	waitmessage
# 69 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	frontier_set FRONTIER_DATA_LVL_MODE, FRONTIER_LVL_50
# 70 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	fallarbortent_save 0
# 71 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	playse SE_SAVE
# 72 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	waitse
# 73 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_AwaitAnotherChallenge2, MSGBOX_DEFAULT
# 74 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	closemessage
# 75 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	setvar VAR_TEMP_CHALLENGE_STATUS, 255
# 76 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	releaseall
	end


FallarborTown_BattleTentLobby_EventScript_ResumeChallenge::
# 81 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	lockall
# 82 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	message FallarborTown_BattleTentLobby_Text_LookingForwardToArrival
# 83 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	waitmessage
# 84 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	fallarbortent_save CHALLENGE_STATUS_SAVING
# 85 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	playse SE_SAVE
# 86 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	waitse
# 87 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	frontier_set FRONTIER_DATA_PAUSED, FALSE
# 88 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	setvar VAR_TEMP_CHALLENGE_STATUS, 255
# 89 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	goto FallarborTown_BattleTentLobby_EventScript_EnterChallenge
	return


FallarborTown_BattleTentLobby_EventScript_Attendant::
# 93 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	lock_faceplayer
# 94 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	fallarbortent_getprize
# 95 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	compare VAR_RESULT, ITEM_NONE
	goto_if_ne FallarborTown_BattleTentLobby_EventScript_Attendant_2
FallarborTown_BattleTentLobby_EventScript_Attendant_1:
# 100 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	special SavePlayerParty
# 101 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_WelcomeToBattleTent, MSGBOX_DEFAULT
# 102 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	goto FallarborTown_BattleTentLobby_EventScript_AskEnterChallenge
	end

FallarborTown_BattleTentLobby_EventScript_Attendant_2:
# 96 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	lockall
# 97 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_BeatThreeTrainers, MSGBOX_DEFAULT
# 98 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	goto FallarborTown_BattleTentLobby_EventScript_GivePrize
	goto FallarborTown_BattleTentLobby_EventScript_Attendant_1


FallarborTown_BattleTentLobby_EventScript_AskEnterChallenge::
# 107 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	message FallarborTown_BattleTentLobby_Text_TakeChallenge
# 108 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	waitmessage
# 109 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	multichoice 17, 6, MULTI_CHALLENGEINFO, FALSE
# 110 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	switch VAR_RESULT
# 111 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	case 0, FallarborTown_BattleTentLobby_EventScript_AskEnterChallenge_3
# 112 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	case 1, FallarborTown_BattleTentLobby_EventScript_AskEnterChallenge_4
# 115 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	case 2, FallarborTown_BattleTentLobby_EventScript_AskEnterChallenge_5
# 116 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	case MULTI_B_PRESSED, FallarborTown_BattleTentLobby_EventScript_AskEnterChallenge_5
FallarborTown_BattleTentLobby_EventScript_AskEnterChallenge_1:
	end

FallarborTown_BattleTentLobby_EventScript_AskEnterChallenge_3:
# 111 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	goto FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge
	goto FallarborTown_BattleTentLobby_EventScript_AskEnterChallenge_1

FallarborTown_BattleTentLobby_EventScript_AskEnterChallenge_4:
# 113 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_ExplainFallarborTent, MSGBOX_DEFAULT
# 114 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	goto FallarborTown_BattleTentLobby_EventScript_AskEnterChallenge
	goto FallarborTown_BattleTentLobby_EventScript_AskEnterChallenge_1

FallarborTown_BattleTentLobby_EventScript_AskEnterChallenge_5:
# 117 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	goto FallarborTown_BattleTentLobby_EventScript_CancelChallenge
	goto FallarborTown_BattleTentLobby_EventScript_AskEnterChallenge_1


FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge::
# 123 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	setvar VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_ARENA
# 124 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	setvar VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES
# 125 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	setvar VAR_RESULT, 2
# 126 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	frontier_checkineligible
# 127 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	compare VAR_0x8004, TRUE
	goto_if_eq FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_2
# 134 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	frontier_set FRONTIER_DATA_LVL_MODE, FRONTIER_LVL_TENT
# 135 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_SelectThreeMons, MSGBOX_DEFAULT
# 136 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	fadescreen FADE_TO_BLACK
# 137 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	setvar VAR_0x8004, 2
# 138 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	choosepartyforbattlefrontier FRONTIER_PARTY_SIZE
# 139 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_5
FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_4:
# 142 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_SaveBeforeChallenge, MSGBOX_YESNO
# 143 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	switch VAR_RESULT
# 144 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	case YES, FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_13
# 145 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	case NO, FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_14
# 146 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	case MULTI_B_PRESSED, FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_14
FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_11:
	end

FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_2:
# 128 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	switch VAR_RESULT
# 129 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	case FRONTIER_LVL_50, FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_9
# 130 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	case FRONTIER_LVL_OPEN, FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_10
FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_7:
	release_end

FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_5:
# 140 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	goto FallarborTown_BattleTentLobby_EventScript_LoadPartyCancelChallenge
	goto FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_4

FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_9:
# 129 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_NotEnoughValidMonsLv50, MSGBOX_DEFAULT
	goto FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_7

FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_10:
# 130 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_NotEnoughValidMonsLvOpen, MSGBOX_DEFAULT
	goto FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_7

FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_13:
# 144 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	goto FallarborTown_BattleTentLobby_EventScript_SaveBeforeChallenge
	goto FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_11

FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_14:
# 147 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	goto FallarborTown_BattleTentLobby_EventScript_LoadPartyCancelChallenge
	goto FallarborTown_BattleTentLobby_EventScript_TryEnterChallenge_11


FallarborTown_BattleTentLobby_EventScript_SaveBeforeChallenge::
# 153 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	setvar VAR_TEMP_CHALLENGE_STATUS, 0
# 154 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	frontier_set FRONTIER_DATA_SELECTED_MON_ORDER
# 155 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	fallarbortent_init
# 156 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	frontier_set FRONTIER_DATA_CHALLENGE_STATUS, CHALLENGE_STATUS_SAVING
# 157 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	frontier_set FRONTIER_DATA_PAUSED, FALSE
# 158 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	special LoadPlayerParty
# 159 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	closemessage
# 160 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	delay 2
# 161 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	call Common_EventScript_SaveGame
# 162 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	setvar VAR_TEMP_CHALLENGE_STATUS, 255
# 163 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq FallarborTown_BattleTentLobby_EventScript_SaveBeforeChallenge_2
FallarborTown_BattleTentLobby_EventScript_SaveBeforeChallenge_1:
# 167 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	goto FallarborTown_BattleTentLobby_EventScript_EnterChallenge
	end

FallarborTown_BattleTentLobby_EventScript_SaveBeforeChallenge_2:
# 164 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	frontier_set FRONTIER_DATA_CHALLENGE_STATUS, 0
# 165 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	goto FallarborTown_BattleTentLobby_EventScript_CancelChallenge
	goto FallarborTown_BattleTentLobby_EventScript_SaveBeforeChallenge_1


FallarborTown_BattleTentLobby_EventScript_EnterChallenge::
# 172 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	special SavePlayerParty
# 173 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	frontier_setpartyorder FRONTIER_PARTY_SIZE
# 174 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_GuideYouToBattleTent, MSGBOX_DEFAULT
# 175 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	closemessage
# 176 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	applymovement LOCALID_FALLARBOR_TENT_ATTENDANT, FallarborTown_BattleTentLobby_EventScript_EnterChallenge_Movement_0
# 177 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	applymovement LOCALID_PLAYER, FallarborTown_BattleTentLobby_EventScript_EnterChallenge_Movement_0
# 178 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	waitmovement 0
# 179 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	opendoor 6, 1
# 180 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	waitdooranim
# 181 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	applymovement LOCALID_FALLARBOR_TENT_ATTENDANT, FallarborTown_BattleTentLobby_EventScript_EnterChallenge_Movement_1
# 182 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	applymovement LOCALID_PLAYER, FallarborTown_BattleTentLobby_EventScript_EnterChallenge_Movement_2
# 183 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	waitmovement 0
# 184 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	closedoor 6, 1
# 185 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	waitdooranim
# 186 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	warp MAP_FALLARBOR_TOWN_BATTLE_TENT_CORRIDOR, 2, 7
# 187 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	setvar VAR_TEMP_CHALLENGE_STATUS, 0
# 188 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	waitstate
	end


FallarborTown_BattleTentLobby_EventScript_LoadPartyCancelChallenge::
# 193 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	special LoadPlayerParty
# 194 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	goto FallarborTown_BattleTentLobby_EventScript_CancelChallenge
	end


FallarborTown_BattleTentLobby_EventScript_CancelChallenge::
# 199 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_AwaitAnotherChallenge, MSGBOX_DEFAULT
	release_end


FallarborTown_BattleTentLobby_EventScript_Hiker::
# 204 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_CameToCampOut, MSGBOX_NPC
	end


FallarborTown_BattleTentLobby_EventScript_LittleBoy::
# 209 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_MakeThinkImJustKid, MSGBOX_NPC
	end


FallarborTown_BattleTentLobby_EventScript_Lass::
# 214 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	lock_faceplayer
# 215 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	goto_if_unset FLAG_RECEIVED_TM_FRUSTRATION, FallarborTown_BattleTentLobby_EventScript_Lass_2
FallarborTown_BattleTentLobby_EventScript_Lass_1:
# 222 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_PowerOfHatred, MSGBOX_DEFAULT
	release_end

FallarborTown_BattleTentLobby_EventScript_Lass_2:
# 216 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_YouLookSoft, MSGBOX_NPC
	giveitem ITEM_TM_FRUSTRATION
# 0 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq FallarborTown_BattleTentLobby_EventScript_Lass_5
FallarborTown_BattleTentLobby_EventScript_Lass_4:
# 220 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	setflag FLAG_RECEIVED_TM_FRUSTRATION
	goto FallarborTown_BattleTentLobby_EventScript_Lass_1

FallarborTown_BattleTentLobby_EventScript_Lass_5:
# 218 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	goto Common_EventScript_ShowBagIsFull
	goto FallarborTown_BattleTentLobby_EventScript_Lass_4


FallarborTown_BattleTentLobby_EventScript_Scott::
# 227 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	lock_faceplayer
# 228 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	goto_if_set FLAG_MET_SCOTT_IN_FALLARBOR, FallarborTown_BattleTentLobby_EventScript_Scott_2
# 232 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_ScottLookingForSomeone, MSGBOX_DEFAULT
# 233 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	addvar VAR_SCOTT_STATE, 1
# 234 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	setflag FLAG_MET_SCOTT_IN_FALLARBOR
	release_end

FallarborTown_BattleTentLobby_EventScript_Scott_2:
# 229 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox FallarborTown_BattleTentLobby_Text_ScottMakeChallenge, MSGBOX_DEFAULT
	release_end


FallarborTown_BattleTentLobby_EventScript_RulesBoard::
# 239 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	lockall
# 240 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox BattleFrontier_BattleArenaLobby_Text_RulesAreListed, MSGBOX_DEFAULT
# 241 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	goto FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard
	end


FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard::
# 246 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	message BattleFrontier_BattleArenaLobby_Text_ReadWhichHeading
# 247 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	waitmessage
# 248 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	multichoice 17, 0, MULTI_FALLARBOR_TENT_RULES, FALSE
# 249 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	switch VAR_RESULT
# 250 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	case 0, FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard_3
# 251 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	case 1, FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard_4
# 252 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	case 2, FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard_5
# 253 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	case 3, FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard_6
# 254 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	case 4, FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard_7
# 255 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	case 5, FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard_8
# 256 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	case MULTI_B_PRESSED, FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard_8
FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard_1:
# 260 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	goto FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard
	end

FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard_3:
# 250 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox BattleTentLobby_Text_ExplainLevelRules, MSGBOX_DEFAULT
	goto FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard_1

FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard_4:
# 251 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox BattleFrontier_BattleArenaLobby_Text_ExplainBattleRules, MSGBOX_DEFAULT
	goto FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard_1

FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard_5:
# 252 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox BattleFrontier_BattleArenaLobby_Text_ExplainMindRules, MSGBOX_DEFAULT
	goto FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard_1

FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard_6:
# 253 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox BattleFrontier_BattleArenaLobby_Text_ExplainSkillRules, MSGBOX_DEFAULT
	goto FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard_1

FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard_7:
# 254 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	msgbox BattleFrontier_BattleArenaLobby_Text_ExplainBodyRules, MSGBOX_DEFAULT
	goto FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard_1

FallarborTown_BattleTentLobby_EventScript_ReadRulesBoard_8:
# 257 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	releaseall
	end


# 176 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
FallarborTown_BattleTentLobby_EventScript_EnterChallenge_Movement_0:
# 176 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	walk_up
# 176 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	walk_up
# 176 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	walk_up
	step_end

# 181 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
FallarborTown_BattleTentLobby_EventScript_EnterChallenge_Movement_1:
# 181 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	walk_up
# 181 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	set_invisible
	step_end

# 182 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
FallarborTown_BattleTentLobby_EventScript_EnterChallenge_Movement_2:
# 182 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	walk_up
# 182 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	walk_up
# 182 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	set_invisible
	step_end

FallarborTown_BattleTentLobby_Text_MakeThinkImJustKid::
# 264 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	.string "Fufufufufu.\p"
	.string "I'm going to make everyone think\n"
	.string "I'm just a kid and let them play down.\p"
	.string "Then, I'll shock them and grab\n"
	.string "the title!$"

FallarborTown_BattleTentLobby_Text_YouLookSoft::
# 274 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	.string "You look kind of soft, kid.\p"
	.string "You should toughen up or some other\n"
	.string "trainer's going to eat you alive.\p"
	.string "Here's a TM to help you out.$"

FallarborTown_BattleTentLobby_Text_PowerOfHatred::
# 283 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	.string "That TM is more powerful the angrier\n"
	.string "your POKéMON becomes.\p"
	.string "Being nice might make you feel better,\n"
	.string "but a real trainer will ruthless in\l"
	.string "winning, no matter the cost.$"

FallarborTown_BattleTentLobby_Text_CameToCampOut::
# 292 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	.string "I heard something about some tent,\n"
	.string "so I came to camp out.\p"
	.string "I didn't know that tents these days\n"
	.string "are so luxurious!\p"
	.string "Since I'm here, I may as well try\n"
	.string "my hand at battling!$"

FallarborTown_BattleTentLobby_Text_ScottLookingForSomeone::
# 303 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	.string "{SPEAKER NAME_SCOTT}Hi, {PLAYER}{KUN}!\n"
	.string "So you came out to this BATTLE TENT!\p"
	.string "The people in these parts tend to be\n"
	.string "easygoing and laid-back.\p"
	.string "But, you see, what I'm looking for are\n"
	.string "people with…\p"
	.string "How should I say this?\p"
	.string "Someone bursting with the desire\n"
	.string "and the drive to win.\p"
	.string "If there were a TRAINER like that,\n"
	.string "I'd immediately…\p"
	.string "Whoops! Never mind!\n"
	.string "Keep working at it!$"

FallarborTown_BattleTentLobby_Text_ScottMakeChallenge::
# 325 "data/maps/FallarborTown_BattleTentLobby/scripts.pory"
	.string "{SPEAKER NAME_SCOTT}Instead of wasting your\n"
	.string "time with the likes of me, why not\l"
	.string "make a challenge?$"
