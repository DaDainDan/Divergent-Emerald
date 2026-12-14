Route119_MapScripts::
# 2 "data/maps/Route119/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, Route119_MapScripts_MAP_SCRIPT_ON_RESUME
# 8 "data/maps/Route119/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, Route119_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

Route119_MapScripts_MAP_SCRIPT_ON_RESUME:
# 3 "data/maps/Route119/scripts.pory"
	goto_if_set FLAG_SYS_CTRL_OBJ_DELETE, Route119_MapScripts_MAP_SCRIPT_ON_RESUME_3
Route119_MapScripts_MAP_SCRIPT_ON_RESUME_1:
	end

Route119_MapScripts_MAP_SCRIPT_ON_RESUME_2:
# 4 "data/maps/Route119/scripts.pory"
	removeobject VAR_LAST_TALKED
	goto Route119_MapScripts_MAP_SCRIPT_ON_RESUME_1

Route119_MapScripts_MAP_SCRIPT_ON_RESUME_3:
	specialvar VAR_RESULT, GetBattleOutcome
# 0 "data/maps/Route119/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq Route119_MapScripts_MAP_SCRIPT_ON_RESUME_2
	goto Route119_MapScripts_MAP_SCRIPT_ON_RESUME_1

Route119_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 9 "data/maps/Route119/scripts.pory"
	call Common_EventScript_SetupRivalGfxId
# 10 "data/maps/Route119/scripts.pory"
	call Common_EventScript_SetupRivalOnBikeGfxId
# 11 "data/maps/Route119/scripts.pory"
	compare VAR_WEATHER_INSTITUTE_STATE, 1
	goto_if_eq Route119_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
Route119_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 16 "data/maps/Route119/scripts.pory"
	special SetRoute119Weather
# 17 "data/maps/Route119/scripts.pory"
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
# 18 "data/maps/Route119/scripts.pory"
	compare VAR_TEMP_1, 104
	goto_if_ge Route119_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
# 21 "data/maps/Route119/scripts.pory"
	call Route119_WildSet2Trigger
Route119_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
	end

Route119_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 12 "data/maps/Route119/scripts.pory"
	setflag FLAG_HIDE_WEATHER_INSTITUTE_2F_WORKERS
# 13 "data/maps/Route119/scripts.pory"
	clearflag FLAG_HIDE_WEATHER_INSTITUTE_1F_WORKERS
# 14 "data/maps/Route119/scripts.pory"
	setvar VAR_WEATHER_INSTITUTE_STATE, 2
	goto Route119_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

Route119_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 19 "data/maps/Route119/scripts.pory"
	call Route119_WildSet1Trigger
	goto Route119_MapScripts_MAP_SCRIPT_ON_TRANSITION_4


Route119_WildSet1Trigger::
# 28 "data/maps/Route119/scripts.pory"
	setvar VAR_ROUTE119_WILD_SET, 1
	return


Route119_WildSet2Trigger::
# 33 "data/maps/Route119/scripts.pory"
	setvar VAR_ROUTE119_WILD_SET, 0
	return


Route119_EventScript_RivalTrigger1::
# 38 "data/maps/Route119/scripts.pory"
	setvar VAR_TEMP_1, 1
# 39 "data/maps/Route119/scripts.pory"
	goto Route119_EventScript_RivalEncounter
	end


Route119_EventScript_RivalTrigger2::
# 44 "data/maps/Route119/scripts.pory"
	setvar VAR_TEMP_1, 2
# 45 "data/maps/Route119/scripts.pory"
	goto Route119_EventScript_RivalEncounter
	end


Route119_EventScript_RivalEncounter::
# 50 "data/maps/Route119/scripts.pory"
	lockall
# 51 "data/maps/Route119/scripts.pory"
	addobject LOCALID_ROUTE119_RIVAL_ON_BIKE
	checkplayergender
# 0 "data/maps/Route119/scripts.pory"
	compare VAR_RESULT, MALE
	goto_if_eq Route119_EventScript_RivalEncounter_2
# 55 "data/maps/Route119/scripts.pory"
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
Route119_EventScript_RivalEncounter_1:
# 57 "data/maps/Route119/scripts.pory"
	delay 65
# 58 "data/maps/Route119/scripts.pory"
	switch VAR_TEMP_1
# 59 "data/maps/Route119/scripts.pory"
	case 1, Route119_EventScript_RivalEncounter_7
# 60 "data/maps/Route119/scripts.pory"
	case 2, Route119_EventScript_RivalEncounter_8
Route119_EventScript_RivalEncounter_5:
# 62 "data/maps/Route119/scripts.pory"
	waitmovement 0
# 63 "data/maps/Route119/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_StepFasterDown
# 64 "data/maps/Route119/scripts.pory"
	waitmovement 0
# 65 "data/maps/Route119/scripts.pory"
	delay 30
# 66 "data/maps/Route119/scripts.pory"
	switch VAR_TEMP_1
# 67 "data/maps/Route119/scripts.pory"
	case 1, Route119_EventScript_RivalEncounter_11
# 68 "data/maps/Route119/scripts.pory"
	case 2, Route119_EventScript_RivalEncounter_12
Route119_EventScript_RivalEncounter_9:
# 70 "data/maps/Route119/scripts.pory"
	removeobject LOCALID_ROUTE119_RIVAL_ON_BIKE
# 71 "data/maps/Route119/scripts.pory"
	addobject LOCALID_ROUTE119_RIVAL
# 72 "data/maps/Route119/scripts.pory"
	delay 30
	checkplayergender
# 0 "data/maps/Route119/scripts.pory"
	compare VAR_RESULT, MALE
	goto_if_eq Route119_EventScript_RivalEncounter_14
# 76 "data/maps/Route119/scripts.pory"
	goto Route119_EventScript_BattleBrendan
Route119_EventScript_RivalEncounter_13:
	end

Route119_EventScript_RivalEncounter_2:
# 53 "data/maps/Route119/scripts.pory"
	playbgm MUS_ENCOUNTER_MAY, TRUE
	goto Route119_EventScript_RivalEncounter_1

Route119_EventScript_RivalEncounter_7:
# 59 "data/maps/Route119/scripts.pory"
	applymovement LOCALID_ROUTE119_RIVAL_ON_BIKE, Route119_EventScript_RivalEncounter_Movement_0
	goto Route119_EventScript_RivalEncounter_5

Route119_EventScript_RivalEncounter_8:
# 60 "data/maps/Route119/scripts.pory"
	applymovement LOCALID_ROUTE119_RIVAL_ON_BIKE, Route119_EventScript_RivalEncounter_Movement_1
	goto Route119_EventScript_RivalEncounter_5

Route119_EventScript_RivalEncounter_11:
# 67 "data/maps/Route119/scripts.pory"
	call Route119_EventScript_SetRivalPos1
	goto Route119_EventScript_RivalEncounter_9

Route119_EventScript_RivalEncounter_12:
# 68 "data/maps/Route119/scripts.pory"
	call Route119_EventScript_SetRivalPos2
	goto Route119_EventScript_RivalEncounter_9

Route119_EventScript_RivalEncounter_14:
# 74 "data/maps/Route119/scripts.pory"
	goto Route119_EventScript_BattleMay
	goto Route119_EventScript_RivalEncounter_13


Route119_EventScript_BattleMay::
# 82 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_MayIntro, MSGBOX_DEFAULT
# 83 "data/maps/Route119/scripts.pory"
	switch VAR_STARTER_MON
# 84 "data/maps/Route119/scripts.pory"
	case PC_CHOSE_TREECKO, Route119_EventScript_BattleMay_3
# 85 "data/maps/Route119/scripts.pory"
	case PC_CHOSE_TORCHIC, Route119_EventScript_BattleMay_4
# 86 "data/maps/Route119/scripts.pory"
	case PC_CHOSE_MUDKIP, Route119_EventScript_BattleMay_5
Route119_EventScript_BattleMay_1:
# 88 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_MayPresentForYou, MSGBOX_DEFAULT
	giveitem ITEM_UTILITY_UMBRELLA
# 0 "data/maps/Route119/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq Route119_EventScript_BattleMay_7
Route119_EventScript_BattleMay_6:
# 93 "data/maps/Route119/scripts.pory"
	setflag FLAG_RECEIVED_HM_FLY
# 94 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_MayExplainFly, MSGBOX_DEFAULT
# 95 "data/maps/Route119/scripts.pory"
	goto Route119_EventScript_RivalExitScottArrive
	end

Route119_EventScript_BattleMay_3:
# 84 "data/maps/Route119/scripts.pory"
	trainerbattle_no_intro TRAINER_MAY_ROUTE_119_TORCHIC, Route119_Text_MayDefeat
	goto Route119_EventScript_BattleMay_1

Route119_EventScript_BattleMay_4:
# 85 "data/maps/Route119/scripts.pory"
	trainerbattle_no_intro TRAINER_MAY_ROUTE_119_MUDKIP, Route119_Text_MayDefeat
	goto Route119_EventScript_BattleMay_1

Route119_EventScript_BattleMay_5:
# 86 "data/maps/Route119/scripts.pory"
	trainerbattle_no_intro TRAINER_MAY_ROUTE_119_TREECKO, Route119_Text_MayDefeat
	goto Route119_EventScript_BattleMay_1

Route119_EventScript_BattleMay_7:
# 90 "data/maps/Route119/scripts.pory"
	call Common_EventScript_BagIsFull
# 91 "data/maps/Route119/scripts.pory"
	clearflag FLAG_ITEM_ROUTE_119_UTILITY_UMBRELLA
	goto Route119_EventScript_BattleMay_6


Route119_EventScript_BattleBrendan::
# 100 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_BrendanIntro, MSGBOX_DEFAULT
# 101 "data/maps/Route119/scripts.pory"
	switch VAR_STARTER_MON
# 102 "data/maps/Route119/scripts.pory"
	case PC_CHOSE_TREECKO, Route119_EventScript_BattleBrendan_3
# 103 "data/maps/Route119/scripts.pory"
	case PC_CHOSE_TORCHIC, Route119_EventScript_BattleBrendan_4
# 104 "data/maps/Route119/scripts.pory"
	case PC_CHOSE_MUDKIP, Route119_EventScript_BattleBrendan_5
Route119_EventScript_BattleBrendan_1:
# 106 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_BrendanIllGiveYouThis, MSGBOX_DEFAULT
	giveitem ITEM_UTILITY_UMBRELLA
# 0 "data/maps/Route119/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq Route119_EventScript_BattleBrendan_7
Route119_EventScript_BattleBrendan_6:
# 111 "data/maps/Route119/scripts.pory"
	setflag FLAG_RECEIVED_HM_FLY
# 112 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_BrendanExplainFly, MSGBOX_DEFAULT
# 113 "data/maps/Route119/scripts.pory"
	goto Route119_EventScript_RivalExitScottArrive
	end

Route119_EventScript_BattleBrendan_3:
# 102 "data/maps/Route119/scripts.pory"
	trainerbattle_no_intro TRAINER_BRENDAN_ROUTE_119_TORCHIC, Route119_Text_BrendanDefeat
	goto Route119_EventScript_BattleBrendan_1

Route119_EventScript_BattleBrendan_4:
# 103 "data/maps/Route119/scripts.pory"
	trainerbattle_no_intro TRAINER_BRENDAN_ROUTE_119_MUDKIP, Route119_Text_BrendanDefeat
	goto Route119_EventScript_BattleBrendan_1

Route119_EventScript_BattleBrendan_5:
# 104 "data/maps/Route119/scripts.pory"
	trainerbattle_no_intro TRAINER_BRENDAN_ROUTE_119_TREECKO, Route119_Text_BrendanDefeat
	goto Route119_EventScript_BattleBrendan_1

Route119_EventScript_BattleBrendan_7:
# 108 "data/maps/Route119/scripts.pory"
	call Common_EventScript_BagIsFull
# 109 "data/maps/Route119/scripts.pory"
	clearflag FLAG_ITEM_ROUTE_119_UTILITY_UMBRELLA
	goto Route119_EventScript_BattleBrendan_6


Route119_EventScript_RivalExitScottArrive::
# 118 "data/maps/Route119/scripts.pory"
	closemessage
# 119 "data/maps/Route119/scripts.pory"
	switch VAR_TEMP_1
# 120 "data/maps/Route119/scripts.pory"
	case 1, Route119_EventScript_RivalExitScottArrive_3
# 121 "data/maps/Route119/scripts.pory"
	case 2, Route119_EventScript_RivalExitScottArrive_4
Route119_EventScript_RivalExitScottArrive_1:
# 123 "data/maps/Route119/scripts.pory"
	removeobject LOCALID_ROUTE119_RIVAL
# 124 "data/maps/Route119/scripts.pory"
	addobject LOCALID_ROUTE119_RIVAL_ON_BIKE
# 125 "data/maps/Route119/scripts.pory"
	delay 30
# 126 "data/maps/Route119/scripts.pory"
	switch VAR_TEMP_1
# 127 "data/maps/Route119/scripts.pory"
	case 1, Route119_EventScript_RivalExitScottArrive_7
# 130 "data/maps/Route119/scripts.pory"
	case 2, Route119_EventScript_RivalExitScottArrive_8
Route119_EventScript_RivalExitScottArrive_5:
# 134 "data/maps/Route119/scripts.pory"
	waitmovement 0
# 135 "data/maps/Route119/scripts.pory"
	removeobject LOCALID_ROUTE119_RIVAL_ON_BIKE
# 136 "data/maps/Route119/scripts.pory"
	setvar VAR_ROUTE119_STATE, 1
# 137 "data/maps/Route119/scripts.pory"
	savebgm MUS_DUMMY
# 138 "data/maps/Route119/scripts.pory"
	fadedefaultbgm
# 139 "data/maps/Route119/scripts.pory"
	delay 60
# 140 "data/maps/Route119/scripts.pory"
	switch VAR_TEMP_1
# 141 "data/maps/Route119/scripts.pory"
	case 1, Route119_EventScript_RivalExitScottArrive_11
# 142 "data/maps/Route119/scripts.pory"
	case 2, Route119_EventScript_RivalExitScottArrive_12
Route119_EventScript_RivalExitScottArrive_9:
# 144 "data/maps/Route119/scripts.pory"
	addobject LOCALID_ROUTE119_SCOTT
# 145 "data/maps/Route119/scripts.pory"
	applymovement LOCALID_ROUTE119_SCOTT, Route119_EventScript_RivalExitScottArrive_Movement_4
# 146 "data/maps/Route119/scripts.pory"
	waitmovement 0
# 147 "data/maps/Route119/scripts.pory"
	addvar VAR_SCOTT_STATE, 1
# 148 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_ScottWayToGoBeSeeingYou, MSGBOX_DEFAULT
# 149 "data/maps/Route119/scripts.pory"
	closemessage
# 150 "data/maps/Route119/scripts.pory"
	switch VAR_TEMP_1
# 151 "data/maps/Route119/scripts.pory"
	case 1, Route119_EventScript_RivalExitScottArrive_15
# 152 "data/maps/Route119/scripts.pory"
	case 2, Route119_EventScript_RivalExitScottArrive_16
Route119_EventScript_RivalExitScottArrive_13:
# 154 "data/maps/Route119/scripts.pory"
	waitmovement 0
# 155 "data/maps/Route119/scripts.pory"
	removeobject LOCALID_ROUTE119_SCOTT
# 156 "data/maps/Route119/scripts.pory"
	releaseall
	end

Route119_EventScript_RivalExitScottArrive_3:
# 120 "data/maps/Route119/scripts.pory"
	call Route119_EventScript_SetRivalPos1
	goto Route119_EventScript_RivalExitScottArrive_1

Route119_EventScript_RivalExitScottArrive_4:
# 121 "data/maps/Route119/scripts.pory"
	call Route119_EventScript_SetRivalPos2
	goto Route119_EventScript_RivalExitScottArrive_1

Route119_EventScript_RivalExitScottArrive_7:
# 128 "data/maps/Route119/scripts.pory"
	applymovement LOCALID_PLAYER, Route119_EventScript_RivalExitScottArrive_Movement_0
# 129 "data/maps/Route119/scripts.pory"
	applymovement LOCALID_ROUTE119_RIVAL_ON_BIKE, Route119_EventScript_RivalExitScottArrive_Movement_1
	goto Route119_EventScript_RivalExitScottArrive_5

Route119_EventScript_RivalExitScottArrive_8:
# 131 "data/maps/Route119/scripts.pory"
	applymovement LOCALID_PLAYER, Route119_EventScript_RivalExitScottArrive_Movement_2
# 132 "data/maps/Route119/scripts.pory"
	applymovement LOCALID_ROUTE119_RIVAL_ON_BIKE, Route119_EventScript_RivalExitScottArrive_Movement_3
	goto Route119_EventScript_RivalExitScottArrive_5

Route119_EventScript_RivalExitScottArrive_11:
# 141 "data/maps/Route119/scripts.pory"
	setobjectxyperm LOCALID_ROUTE119_SCOTT, 27, 25
	goto Route119_EventScript_RivalExitScottArrive_9

Route119_EventScript_RivalExitScottArrive_12:
# 142 "data/maps/Route119/scripts.pory"
	setobjectxyperm LOCALID_ROUTE119_SCOTT, 28, 25
	goto Route119_EventScript_RivalExitScottArrive_9

Route119_EventScript_RivalExitScottArrive_15:
# 151 "data/maps/Route119/scripts.pory"
	applymovement LOCALID_ROUTE119_SCOTT, Route119_EventScript_RivalExitScottArrive_Movement_5
	goto Route119_EventScript_RivalExitScottArrive_13

Route119_EventScript_RivalExitScottArrive_16:
# 152 "data/maps/Route119/scripts.pory"
	applymovement LOCALID_ROUTE119_SCOTT, Route119_EventScript_RivalExitScottArrive_Movement_6
	goto Route119_EventScript_RivalExitScottArrive_13


Route119_EventScript_SetRivalPos1::
# 161 "data/maps/Route119/scripts.pory"
	setobjectxyperm LOCALID_ROUTE119_RIVAL, 25, 32
# 162 "data/maps/Route119/scripts.pory"
	setobjectxyperm LOCALID_ROUTE119_RIVAL_ON_BIKE, 25, 32
	return


Route119_EventScript_SetRivalPos2::
# 167 "data/maps/Route119/scripts.pory"
	setobjectxyperm LOCALID_ROUTE119_RIVAL, 26, 32
# 168 "data/maps/Route119/scripts.pory"
	setobjectxyperm LOCALID_ROUTE119_RIVAL_ON_BIKE, 26, 32
	return


Route119_EventScript_CyclingTriathleteM::
# 173 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_TallGrassSnaresBikeTires, MSGBOX_NPC
	end


Route119_EventScript_RouteSignFortree::
# 178 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_RouteSignFortree, MSGBOX_SIGN
	end


Route119_EventScript_WeatherInstituteSign::
# 183 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_WeatherInstitute, MSGBOX_SIGN
	end


Route119_EventScript_MoveTutor::
# 188 "data/maps/Route119/scripts.pory"
	lock_faceplayer
# 189 "data/maps/Route119/scripts.pory"
	goto_if_unset FLAG_MET_ROUTE_119_FERAL_TUTOR, Route119_EventScript_MoveTutor_2
Route119_EventScript_MoveTutor_1:
# 193 "data/maps/Route119/scripts.pory"
	msgbox Route119_EventScript_MoveTutor_Text_0, MSGBOX_DEFAULT
# 194 "data/maps/Route119/scripts.pory"
	setvar VAR_TEMP_C, SCROLL_MULTI_FERAL_MOVE_TUTOR
# 195 "data/maps/Route119/scripts.pory"
	setvar VAR_0x8006, 0
# 196 "data/maps/Route119/scripts.pory"
	goto Route119_EventScript_ChooseFeralMove
	end

Route119_EventScript_MoveTutor_2:
# 190 "data/maps/Route119/scripts.pory"
	msgbox Route119_EventScript_MoveTutor_Text_0, MSGBOX_DEFAULT
# 191 "data/maps/Route119/scripts.pory"
	setflag FLAG_MET_ROUTE_119_FERAL_TUTOR
	goto Route119_EventScript_MoveTutor_1


Route119_EventScript_ChooseFeralMove::
# 201 "data/maps/Route119/scripts.pory"
	setvar VAR_0x8004, SCROLL_MULTI_FERAL_MOVE_TUTOR
# 202 "data/maps/Route119/scripts.pory"
	special ShowScrollableMultichoice
# 203 "data/maps/Route119/scripts.pory"
	copyvar VAR_TEMP_FRONTIER_TUTOR_SELECTION, VAR_RESULT
# 204 "data/maps/Route119/scripts.pory"
	switch VAR_RESULT
# 205 "data/maps/Route119/scripts.pory"
	case 0, Route119_EventScript_ChooseFeralMove_3
# 206 "data/maps/Route119/scripts.pory"
	case 1, Route119_EventScript_ChooseFeralMove_4
# 207 "data/maps/Route119/scripts.pory"
	case 2, Route119_EventScript_ChooseFeralMove_5
# 208 "data/maps/Route119/scripts.pory"
	case 3, Route119_EventScript_ChooseFeralMove_6
# 209 "data/maps/Route119/scripts.pory"
	case 4, Route119_EventScript_ChooseFeralMove_7
# 210 "data/maps/Route119/scripts.pory"
	case 5, Route119_EventScript_ChooseFeralMove_8
# 211 "data/maps/Route119/scripts.pory"
	case 6, Route119_EventScript_ChooseFeralMove_9
# 212 "data/maps/Route119/scripts.pory"
	case 7, Route119_EventScript_ChooseFeralMove_10
# 213 "data/maps/Route119/scripts.pory"
	case 8, Route119_EventScript_ChooseFeralMove_11
# 214 "data/maps/Route119/scripts.pory"
	case MULTI_B_PRESSED, Route119_EventScript_ChooseFeralMove_11
Route119_EventScript_ChooseFeralMove_1:
# 217 "data/maps/Route119/scripts.pory"
	goto Route119_EventScript_ConfirmMoveSelection
	end

Route119_EventScript_ChooseFeralMove_3:
# 205 "data/maps/Route119/scripts.pory"
	setvar VAR_0x8005, MOVE_DRAGON_CLAW
	goto Route119_EventScript_ChooseFeralMove_1

Route119_EventScript_ChooseFeralMove_4:
# 206 "data/maps/Route119/scripts.pory"
	setvar VAR_0x8005, MOVE_METAL_CLAW
	goto Route119_EventScript_ChooseFeralMove_1

Route119_EventScript_ChooseFeralMove_5:
# 207 "data/maps/Route119/scripts.pory"
	setvar VAR_0x8005, MOVE_SHADOW_CLAW
	goto Route119_EventScript_ChooseFeralMove_1

Route119_EventScript_ChooseFeralMove_6:
# 208 "data/maps/Route119/scripts.pory"
	setvar VAR_0x8005, MOVE_SICKLE_CLAW
	goto Route119_EventScript_ChooseFeralMove_1

Route119_EventScript_ChooseFeralMove_7:
# 209 "data/maps/Route119/scripts.pory"
	setvar VAR_0x8005, MOVE_FIRE_FANG
	goto Route119_EventScript_ChooseFeralMove_1

Route119_EventScript_ChooseFeralMove_8:
# 210 "data/maps/Route119/scripts.pory"
	setvar VAR_0x8005, MOVE_ICE_FANG
	goto Route119_EventScript_ChooseFeralMove_1

Route119_EventScript_ChooseFeralMove_9:
# 211 "data/maps/Route119/scripts.pory"
	setvar VAR_0x8005, MOVE_POISON_FANG
	goto Route119_EventScript_ChooseFeralMove_1

Route119_EventScript_ChooseFeralMove_10:
# 212 "data/maps/Route119/scripts.pory"
	setvar VAR_0x8005, MOVE_THUNDER_FANG
	goto Route119_EventScript_ChooseFeralMove_1

Route119_EventScript_ChooseFeralMove_11:
# 215 "data/maps/Route119/scripts.pory"
	goto Route119_EventScript_ExitTutorMoveSelect
	goto Route119_EventScript_ChooseFeralMove_1


Route119_EventScript_ConfirmMoveSelection::
# 222 "data/maps/Route119/scripts.pory"
	special BufferBattleFrontierTutorMoveName
# 223 "data/maps/Route119/scripts.pory"
	msgbox Route119_EventScript_MoveTutor_Text_0, MSGBOX_YESNO
# 224 "data/maps/Route119/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq Route119_EventScript_ConfirmMoveSelection_2
Route119_EventScript_ConfirmMoveSelection_1:
	checkitem ITEM_TINY_MUSHROOM
# 0 "data/maps/Route119/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq Route119_EventScript_ConfirmMoveSelection_5
# 244 "data/maps/Route119/scripts.pory"
	msgbox Route119_EventScript_MoveTutor_Text_0, MSGBOX_DEFAULT
# 245 "data/maps/Route119/scripts.pory"
	goto Route119_EventScript_ExitTutorMoveSelect
	end

Route119_EventScript_ConfirmMoveSelection_2:
# 225 "data/maps/Route119/scripts.pory"
	message Route119_EventScript_MoveTutor_Text_0
# 226 "data/maps/Route119/scripts.pory"
	waitmessage
# 227 "data/maps/Route119/scripts.pory"
	setvar VAR_0x8006, 1
# 228 "data/maps/Route119/scripts.pory"
	goto Route119_EventScript_ChooseFeralMove
	goto Route119_EventScript_ConfirmMoveSelection_1

Route119_EventScript_ConfirmMoveSelection_5:
# 231 "data/maps/Route119/scripts.pory"
	msgbox Route119_EventScript_MoveTutor_Text_0, MSGBOX_DEFAULT
# 232 "data/maps/Route119/scripts.pory"
	fadescreen FADE_TO_BLACK
# 233 "data/maps/Route119/scripts.pory"
	special CloseBattleFrontierTutorWindow
# 234 "data/maps/Route119/scripts.pory"
	chooseboxmon SELECT_PC_MON_MOVE_TUTOR
# 235 "data/maps/Route119/scripts.pory"
	waitstate
# 236 "data/maps/Route119/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq Route119_EventScript_ConfirmMoveSelection_8
# 240 "data/maps/Route119/scripts.pory"
	msgbox Route119_EventScript_MoveTutor_Text_0, MSGBOX_DEFAULT
# 241 "data/maps/Route119/scripts.pory"
	removeitem ITEM_TINY_MUSHROOM, 1
	release_end

Route119_EventScript_ConfirmMoveSelection_8:
# 237 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_DeclineTutor, MSGBOX_DEFAULT
	release_end


Route119_EventScript_ExitTutorMoveSelect::
# 250 "data/maps/Route119/scripts.pory"
	special CloseBattleFrontierTutorWindow
# 251 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_DeclineTutor, MSGBOX_DEFAULT
	release_end


Route119_EventScript_Brent::
# 260 "data/maps/Route119/scripts.pory"
	trainerbattle_single TRAINER_BRENT, Route119_Text_BrentIntro, Route119_Text_BrentDefeat
# 261 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_BrentPostBattle, MSGBOX_AUTOCLOSE
	end


Route119_EventScript_Elias::
# 266 "data/maps/Route119/scripts.pory"
	trainerbattle_single TRAINER_ELIAS, Route119_Text_EliasIntro, Route119_Text_EliasDefeat
# 267 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_EliasPostBattle, MSGBOX_AUTOCLOSE
	end


Route119_EventScript_Taylor::
# 272 "data/maps/Route119/scripts.pory"
	trainerbattle_single TRAINER_TAYLOR, Route119_Text_TaylorIntro, Route119_Text_TaylorDefeat
# 273 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_TaylorPostBattle, MSGBOX_AUTOCLOSE
	end


Route119_EventScript_Jason::
# 278 "data/maps/Route119/scripts.pory"
	trainerbattle_single TRAINER_JASON, Route119_Text_JasonIntro, Route119_Text_JasonDefeat
# 279 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_JasonPostBattle, MSGBOX_AUTOCLOSE
	end


Route119_EventScript_Greg::
# 284 "data/maps/Route119/scripts.pory"
	trainerbattle_single TRAINER_GREG, Route119_Text_GregIntro, Route119_Text_GregDefeat
# 285 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_GregPostBattle, MSGBOX_AUTOCLOSE
	end


Route119_EventScript_Kent::
# 290 "data/maps/Route119/scripts.pory"
	trainerbattle_single TRAINER_KENT, Route119_Text_KentIntro, Route119_Text_KentDefeat
# 291 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_KentPostBattle, MSGBOX_AUTOCLOSE
	end


Route119_EventScript_Jackson::
# 296 "data/maps/Route119/scripts.pory"
	trainerbattle_single TRAINER_JACKSON_1, Route119_Text_JacksonIntro, Route119_Text_JacksonDefeat, Route119_EventScript_RegisterJackson
	specialvar VAR_RESULT, ShouldTryRematchBattle
# 0 "data/maps/Route119/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq Route119_EventScript_Jackson_2
# 302 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_JacksonPostBattle, MSGBOX_DEFAULT
	release_end

Route119_EventScript_Jackson_2:
# 298 "data/maps/Route119/scripts.pory"
	trainerbattle_rematch TRAINER_JACKSON_1, Route119_Text_JacksonRematchIntro, Route119_Text_JacksonRematchDefeat
# 299 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_JacksonPostRematch, MSGBOX_AUTOCLOSE
	end


Route119_EventScript_RegisterJackson::
# 307 "data/maps/Route119/scripts.pory"
	special PlayerFaceTrainerAfterBattle
# 308 "data/maps/Route119/scripts.pory"
	waitmovement 0
# 309 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_JacksonRegister, MSGBOX_DEFAULT
# 310 "data/maps/Route119/scripts.pory"
	register_matchcall TRAINER_JACKSON_1
	release_end


Route119_EventScript_Catherine::
# 315 "data/maps/Route119/scripts.pory"
	trainerbattle_single TRAINER_CATHERINE_1, Route119_Text_CatherineIntro, Route119_Text_CatherineDefeat, Route119_EventScript_RegisterCatherine
	specialvar VAR_RESULT, ShouldTryRematchBattle
# 0 "data/maps/Route119/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq Route119_EventScript_Catherine_2
# 321 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_CatherinePostBattle, MSGBOX_DEFAULT
	release_end

Route119_EventScript_Catherine_2:
# 317 "data/maps/Route119/scripts.pory"
	trainerbattle_rematch TRAINER_CATHERINE_1, Route119_Text_CatherineRematchIntro, Route119_Text_CatherineRematchDefeat
# 318 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_CatherinePostRematch, MSGBOX_AUTOCLOSE
	end


Route119_EventScript_RegisterCatherine::
# 326 "data/maps/Route119/scripts.pory"
	special PlayerFaceTrainerAfterBattle
# 327 "data/maps/Route119/scripts.pory"
	waitmovement 0
# 328 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_CatherineRegister, MSGBOX_DEFAULT
# 329 "data/maps/Route119/scripts.pory"
	register_matchcall TRAINER_CATHERINE_1
	release_end


Route119_EventScript_Hugh::
# 334 "data/maps/Route119/scripts.pory"
	trainerbattle_single TRAINER_HUGH, Route119_Text_HughIntro, Route119_Text_HughDefeat
# 335 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_HughPostBattle, MSGBOX_AUTOCLOSE
	end


Route119_EventScript_Phil::
# 340 "data/maps/Route119/scripts.pory"
	trainerbattle_single TRAINER_PHIL, Route119_Text_PhilIntro, Route119_Text_PhilDefeat
# 341 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_PhilPostBattle, MSGBOX_AUTOCLOSE
	end


Route119_EventScript_Yasu::
# 346 "data/maps/Route119/scripts.pory"
	trainerbattle_single TRAINER_YASU, Route119_Text_YasuIntro, Route119_Text_YasuDefeat
# 347 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_YasuPostBattle, MSGBOX_AUTOCLOSE
	end


Route119_EventScript_Takashi::
# 352 "data/maps/Route119/scripts.pory"
	trainerbattle_single TRAINER_TAKASHI, Route119_Text_TakashiIntro, Route119_Text_TakashiDefeat
# 353 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_TakashiPostBattle, MSGBOX_AUTOCLOSE
	end


Route119_EventScript_Hideo::
# 358 "data/maps/Route119/scripts.pory"
	trainerbattle_single TRAINER_HIDEO, Route119_Text_HideoIntro, Route119_Text_HideoDefeat
# 359 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_HideoPostBattle, MSGBOX_AUTOCLOSE
	end


Route119_EventScript_Chris::
# 364 "data/maps/Route119/scripts.pory"
	trainerbattle_single TRAINER_CHRIS, Route119_Text_ChrisIntro, Route119_Text_ChrisDefeat
# 365 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_ChrisPostBattle, MSGBOX_AUTOCLOSE
	end


Route119_EventScript_Fabian::
# 370 "data/maps/Route119/scripts.pory"
	trainerbattle_single TRAINER_FABIAN, Route119_Text_FabianIntro, Route119_Text_FabianDefeat
# 371 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_FabianPostBattle, MSGBOX_AUTOCLOSE
	end


Route119_EventScript_Dayton::
# 376 "data/maps/Route119/scripts.pory"
	trainerbattle_single TRAINER_DAYTON, Route119_Text_DaytonIntro, Route119_Text_DaytonDefeat
# 377 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_DaytonPostBattle, MSGBOX_AUTOCLOSE
	end


Route119_EventScript_Rachel::
# 382 "data/maps/Route119/scripts.pory"
	trainerbattle_single TRAINER_RACHEL, Route119_Text_RachelIntro, Route119_Text_RachelDefeat
# 383 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_RachelPostBattle, MSGBOX_AUTOCLOSE
	end


Route119_EventScript_BridgeAquaGrunt1::
# 388 "data/maps/Route119/scripts.pory"
	lock_faceplayer
# 389 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_StayAwayFromWeatherInstitute, MSGBOX_DEFAULT
# 390 "data/maps/Route119/scripts.pory"
	goto Common_EventScript_FaceOriginalDirection
	return


Route119_EventScript_BridgeAquaGrunt2::
# 394 "data/maps/Route119/scripts.pory"
	lock_faceplayer
# 395 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_DontGoNearWeatherInstitute, MSGBOX_DEFAULT
# 396 "data/maps/Route119/scripts.pory"
	goto Common_EventScript_FaceOriginalDirection
	return


Route119_EventScript_Boy1::
# 400 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_ThoughtFlyByCatchingBirdMons, MSGBOX_NPC
	end


Route119_EventScript_Boy2::
# 405 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_CanYourMonMakeSecretBase, MSGBOX_NPC
	end


Route119_EventScript_TrainerTipsDecoration::
# 410 "data/maps/Route119/scripts.pory"
	msgbox Route119_Text_TrainerTipsDecoration, MSGBOX_SIGN
	end


Route119_EventScript_ScottWonAtFortreeGymCall::
# 415 "data/maps/Route119/scripts.pory"
	lockall
# 416 "data/maps/Route119/scripts.pory"
	pokenavcall Route119_Text_ScottYouWonAtFortreeGym
# 417 "data/maps/Route119/scripts.pory"
	waitmessage
# 418 "data/maps/Route119/scripts.pory"
	clearflag FLAG_SCOTT_CALL_FORTREE_GYM
# 419 "data/maps/Route119/scripts.pory"
	addvar VAR_SCOTT_STATE, 1
# 420 "data/maps/Route119/scripts.pory"
	releaseall
	end


# 59 "data/maps/Route119/scripts.pory"
Route119_EventScript_RivalEncounter_Movement_0:
# 59 "data/maps/Route119/scripts.pory"
	run_right
# 59 "data/maps/Route119/scripts.pory"
	run_right
# 59 "data/maps/Route119/scripts.pory"
	run_right
# 59 "data/maps/Route119/scripts.pory"
	run_right
# 59 "data/maps/Route119/scripts.pory"
	run_right
# 59 "data/maps/Route119/scripts.pory"
	run_right
# 59 "data/maps/Route119/scripts.pory"
	run_right
# 59 "data/maps/Route119/scripts.pory"
	run_right
# 59 "data/maps/Route119/scripts.pory"
	run_up
	step_end

# 60 "data/maps/Route119/scripts.pory"
Route119_EventScript_RivalEncounter_Movement_1:
# 60 "data/maps/Route119/scripts.pory"
	run_right
# 60 "data/maps/Route119/scripts.pory"
	run_right
# 60 "data/maps/Route119/scripts.pory"
	run_right
# 60 "data/maps/Route119/scripts.pory"
	run_right
# 60 "data/maps/Route119/scripts.pory"
	run_right
# 60 "data/maps/Route119/scripts.pory"
	run_right
# 60 "data/maps/Route119/scripts.pory"
	run_right
# 60 "data/maps/Route119/scripts.pory"
	run_right
# 60 "data/maps/Route119/scripts.pory"
	run_right
# 60 "data/maps/Route119/scripts.pory"
	run_up
	step_end

# 128 "data/maps/Route119/scripts.pory"
Route119_EventScript_RivalExitScottArrive_Movement_0:
# 128 "data/maps/Route119/scripts.pory"
	delay_16
# 128 "data/maps/Route119/scripts.pory"
	step_faster_right
# 128 "data/maps/Route119/scripts.pory"
	delay_8
# 128 "data/maps/Route119/scripts.pory"
	step_faster_up
	step_end

# 129 "data/maps/Route119/scripts.pory"
Route119_EventScript_RivalExitScottArrive_Movement_1:
# 129 "data/maps/Route119/scripts.pory"
	run_right
# 129 "data/maps/Route119/scripts.pory"
	run_up
# 129 "data/maps/Route119/scripts.pory"
	run_up
# 129 "data/maps/Route119/scripts.pory"
	run_up
# 129 "data/maps/Route119/scripts.pory"
	run_right
# 129 "data/maps/Route119/scripts.pory"
	run_up
# 129 "data/maps/Route119/scripts.pory"
	run_up
# 129 "data/maps/Route119/scripts.pory"
	run_up
# 129 "data/maps/Route119/scripts.pory"
	run_up
	step_end

# 131 "data/maps/Route119/scripts.pory"
Route119_EventScript_RivalExitScottArrive_Movement_2:
# 131 "data/maps/Route119/scripts.pory"
	delay_16
# 131 "data/maps/Route119/scripts.pory"
	step_faster_left
# 131 "data/maps/Route119/scripts.pory"
	delay_8
# 131 "data/maps/Route119/scripts.pory"
	step_faster_up
	step_end

# 132 "data/maps/Route119/scripts.pory"
Route119_EventScript_RivalExitScottArrive_Movement_3:
# 132 "data/maps/Route119/scripts.pory"
	run_left
# 132 "data/maps/Route119/scripts.pory"
	run_up
# 132 "data/maps/Route119/scripts.pory"
	run_up
# 132 "data/maps/Route119/scripts.pory"
	run_up
# 132 "data/maps/Route119/scripts.pory"
	run_right
# 132 "data/maps/Route119/scripts.pory"
	run_right
# 132 "data/maps/Route119/scripts.pory"
	run_up
# 132 "data/maps/Route119/scripts.pory"
	run_up
# 132 "data/maps/Route119/scripts.pory"
	run_up
# 132 "data/maps/Route119/scripts.pory"
	run_up
	step_end

# 145 "data/maps/Route119/scripts.pory"
Route119_EventScript_RivalExitScottArrive_Movement_4:
# 145 "data/maps/Route119/scripts.pory"
	walk_down
# 145 "data/maps/Route119/scripts.pory"
	walk_down
# 145 "data/maps/Route119/scripts.pory"
	walk_down
# 145 "data/maps/Route119/scripts.pory"
	walk_down
# 145 "data/maps/Route119/scripts.pory"
	walk_left
# 145 "data/maps/Route119/scripts.pory"
	walk_left
# 145 "data/maps/Route119/scripts.pory"
	walk_down
	step_end

# 151 "data/maps/Route119/scripts.pory"
Route119_EventScript_RivalExitScottArrive_Movement_5:
# 151 "data/maps/Route119/scripts.pory"
	walk_up
# 151 "data/maps/Route119/scripts.pory"
	walk_right
# 151 "data/maps/Route119/scripts.pory"
	walk_right
# 151 "data/maps/Route119/scripts.pory"
	walk_up
# 151 "data/maps/Route119/scripts.pory"
	walk_up
# 151 "data/maps/Route119/scripts.pory"
	walk_up
# 151 "data/maps/Route119/scripts.pory"
	walk_up
# 151 "data/maps/Route119/scripts.pory"
	walk_up
	step_end

# 152 "data/maps/Route119/scripts.pory"
Route119_EventScript_RivalExitScottArrive_Movement_6:
# 152 "data/maps/Route119/scripts.pory"
	walk_up
# 152 "data/maps/Route119/scripts.pory"
	walk_right
# 152 "data/maps/Route119/scripts.pory"
	walk_up
# 152 "data/maps/Route119/scripts.pory"
	walk_up
# 152 "data/maps/Route119/scripts.pory"
	walk_up
# 152 "data/maps/Route119/scripts.pory"
	walk_up
# 152 "data/maps/Route119/scripts.pory"
	walk_up
	step_end

Route119_EventScript_MoveTutor_Text_0:
# 190 "data/maps/Route119/scripts.pory"
	.string "…$"

Route119_Text_DeclineTutor::
# 255 "data/maps/Route119/scripts.pory"
	.string "…$"

Route119_Text_MayIntro::
# 424 "data/maps/Route119/scripts.pory"
	.string "{SPEAKER NAME_MAY}{PLAYER}{KUN}!\n"
	.string "Where were you? I was looking for you!\p"
	.string "How much stronger have you gotten?\n"
	.string "Let me check for you!\p"
	.string "Ready with your POKéMON?\n"
	.string "Of course you are! Go!$"

Route119_Text_MayDefeat::
# 435 "data/maps/Route119/scripts.pory"
	.string "Achah!\n"
	.string "{PLAYER}{KUN}, you're strong!\p"
	.string "I was worried that you might be\n"
	.string "struggling with your training.$"

Route119_Text_MayPresentForYou::
# 443 "data/maps/Route119/scripts.pory"
	.string "{SPEAKER NAME_MAY}But I had absolutely nothing to\n"
	.string "worry about! Keep it up!\p"
	.string "And, here! I have a present for you.$"

Route119_Text_MayExplainFly::
# 450 "data/maps/Route119/scripts.pory"
	.string "{SPEAKER NAME_MAY}Use FLY, and your POKéMON will\n"
	.string "instantly carry you to any town you've\l"
	.string "already visited.\p"
	.string "But, to use FLY, you have to get\n"
	.string "the GYM BADGE from FORTREE CITY.\l"
	.string "That's important, so don't forget.\p"
	.string "You should FLY home and visit\n"
	.string "LITTLEROOT for a change.\p"
	.string "I bet your mom's worried about you,\n"
	.string "{PLAYER}{KUN}.\p"
	.string "Well, let's meet again somewhere!$"

Route119_Text_BrendanIntro::
# 468 "data/maps/Route119/scripts.pory"
	.string "{SPEAKER NAME_BRENDAN}{PLAYER}! So this is where\n"
	.string "you've been looking for POKéMON?\p"
	.string "Let me see how good you got.\n"
	.string "I'll test you!\p"
	.string "Now!\n"
	.string "It's a battle, so battle!$"

Route119_Text_BrendanDefeat::
# 479 "data/maps/Route119/scripts.pory"
	.string "Hmm…\n"
	.string "You've gotten pretty darn decent.$"

Route119_Text_BrendanIllGiveYouThis::
# 484 "data/maps/Route119/scripts.pory"
	.string "{SPEAKER NAME_BRENDAN}I'd say you're good enough\n"
	.string "to search for POKéMON anywhere.\p"
	.string "Here, I'll give you this.\n"
	.string "Try it out.$"

Route119_Text_BrendanExplainFly::
# 492 "data/maps/Route119/scripts.pory"
	.string "{SPEAKER NAME_BRENDAN}Use FLY, and your POKéMON\n"
	.string "instantly carries you to any town\l"
	.string "you've already visited.\p"
	.string "But you need the FORTREE GYM BADGE \n"
	.string "to do that.\p"
	.string "Anyway, I have to move along.$"

Route119_Text_ScottWayToGoBeSeeingYou::
# 503 "data/maps/Route119/scripts.pory"
	.string "{SPEAKER NAME_SCOTT}Hahahah!\n"
	.string "Way to go, {PLAYER}{KUN}!\p"
	.string "I just passed by a TRAINER riding\n"
	.string "a BIKE.\p"
	.string "You just beat that TRAINER, didn't you?\n"
	.string "It was pretty obvious that you did.\p"
	.string "The kid looked really upset with\n"
	.string "a face all red from anger.\p"
	.string "I sure seem to run into you often.\n"
	.string "Are you off to FORTREE GYM next?\p"
	.string "I expect that you'll do well at the GYM.\n"
	.string "Well, I'll be seeing you!$"

Route119_Text_ScottYouWonAtFortreeGym::
# 523 "data/maps/Route119/scripts.pory"
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "{SPEAKER NAME_SCOTT}Hiya, {PLAYER}{KUN}, it's me!\p"
	.string "Just as I thought, you won at\n"
	.string "the FORTREE GYM.\p"
	.string "Your strength…\n"
	.string "Perhaps you really are the TRAINER\l"
	.string "that I've been searching for.\p"
	.string "Remember, you have a fan in me.\n"
	.string "I'll be cheering from the sidelines.\l"
	.string "Keep up the great work!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

Route119_Text_StayAwayFromWeatherInstitute::
# 544 "data/maps/Route119/scripts.pory"
	.string "We're standing lookout here.\p"
	.string "Hey, you! Stay away from the WEATHER\n"
	.string "INSTITUTE. It's not safe.$"

Route119_Text_DontGoNearWeatherInstitute::
# 551 "data/maps/Route119/scripts.pory"
	.string "Lookout duty is surprisingly boring.\p"
	.string "Hey, you! Please don't go near the\n"
	.string "WEATHER INSTITUTE.$"

Route119_Text_ThoughtFlyByCatchingBirdMons::
# 558 "data/maps/Route119/scripts.pory"
	.string "I thought you FLY by catching a whole\n"
	.string "flock of BIRD POKéMON, and then\l"
	.string "hanging on to them somehow.\p"
	.string "But it turns out there's an HM move\n"
	.string "called FLY!\p"
	.string "I wish I'd known about that a long\n"
	.string "time ago…$"

Route119_Text_TallGrassSnaresBikeTires::
# 570 "data/maps/Route119/scripts.pory"
	.string "Tch…\n"
	.string "It's a no-go…\p"
	.string "The tall grass snares BIKE tires.\n"
	.string "There's no way you can cycle here.$"

Route119_Text_CanYourMonMakeSecretBase::
# 578 "data/maps/Route119/scripts.pory"
	.string "Can your POKéMON use its SECRET POWER\n"
	.string "on a big pile of grass and make a\l"
	.string "SECRET BASE?$"

Route119_Text_RouteSignFortree::
# 584 "data/maps/Route119/scripts.pory"
	.string "ROUTE 119\n"
	.string "{RIGHT_ARROW} FORTREE CITY$"

Route119_Text_WeatherInstitute::
# 589 "data/maps/Route119/scripts.pory"
	.string "WEATHER INSTITUTE$"

Route119_Text_TrainerTipsDecoration::
# 593 "data/maps/Route119/scripts.pory"
	.string "TRAINER TIPS\p"
	.string "Up to sixteen decorations and\n"
	.string "furniture items can be placed in\l"
	.string "a SECRET BASE.\p"
	.string "Pick your favorite items and create\n"
	.string "your very own SECRET BASE exactly the\l"
	.string "way you want.$"

Route119_Text_DragonClawDesc::
# 605 "data/maps/Route119/scripts.pory"
	.string "A swipe of sharp\n"
	.string "claws filled with\n"
	.string "draconic fury.$"

Route119_Text_MetalClawDesc::
# 611 "data/maps/Route119/scripts.pory"
	.string "A swipe of sharp\n"
	.string "steel-like claws.\n"
	.string "Can lower Def.$"

Route119_Text_ShadowClawDesc::
# 617 "data/maps/Route119/scripts.pory"
	.string "A swipe of sharp\n"
	.string "cursed claws that\n"
	.string "can lower Sp. Def.$"

Route119_Text_SickleClawDesc::
# 623 "data/maps/Route119/scripts.pory"
	.string "A swipe of sharp\n"
	.string "chilled claws that\n"
	.string "can frostbite.$"

Route119_Text_FireFangDesc::
# 629 "data/maps/Route119/scripts.pory"
	.string "A bite with sharp\n"
	.string "fangs that can\n"
	.string "inflict burn.$"

Route119_Text_IceFangDesc::
# 635 "data/maps/Route119/scripts.pory"
	.string "A bite with sharp\n"
	.string "fangs that can\n"
	.string "inflict frost.$"

Route119_Text_PoisonFangDesc::
# 641 "data/maps/Route119/scripts.pory"
	.string "A bite with sharp\n"
	.string "fangs that can\n"
	.string "inflict poison.$"

Route119_Text_ThunderFangDesc::
# 647 "data/maps/Route119/scripts.pory"
	.string "A bite with sharp\n"
	.string "fangs that can\n"
	.string "cause paralysis.$"
