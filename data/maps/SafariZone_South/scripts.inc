SafariZone_South_MapScripts::
# 2 "data/maps/SafariZone_South/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SafariZone_South_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 9 "data/maps/SafariZone_South/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SafariZone_South_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

SafariZone_South_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/SafariZone_South/scripts.pory"
	compare VAR_SAFARI_WARP_STATE, SAFARI_WARP_ENTERING
	goto_if_eq SafariZone_South_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
SafariZone_South_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
	end

SafariZone_South_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 4 "data/maps/SafariZone_South/scripts.pory"
	setvar VAR_TEMP_0, 1
# 5 "data/maps/SafariZone_South/scripts.pory"
	setobjectxyperm LOCALID_SAFARI_EXIT_ATTENDANT, 31, 34
	goto SafariZone_South_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

SafariZone_South_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 10 "data/maps/SafariZone_South/scripts.pory"
	map_script_2 VAR_TEMP_0, 1, SafariZone_South_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE_0
	.2byte 0

SafariZone_South_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE_0:
# 11 "data/maps/SafariZone_South/scripts.pory"
	lockall
# 12 "data/maps/SafariZone_South/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
# 13 "data/maps/SafariZone_South/scripts.pory"
	waitmovement 0
# 14 "data/maps/SafariZone_South/scripts.pory"
	applymovement LOCALID_SAFARI_EXIT_ATTENDANT, SafariZone_South_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE_0_Movement_0
# 15 "data/maps/SafariZone_South/scripts.pory"
	waitmovement 0
# 16 "data/maps/SafariZone_South/scripts.pory"
	setobjectxyperm LOCALID_SAFARI_EXIT_ATTENDANT, 32, 34
# 17 "data/maps/SafariZone_South/scripts.pory"
	setvar VAR_TEMP_0, 0
# 18 "data/maps/SafariZone_South/scripts.pory"
	releaseall
	end


SafariZone_South_EventScript_Boy::
# 25 "data/maps/SafariZone_South/scripts.pory"
	msgbox SafariZone_South_Text_Boy, MSGBOX_NPC
	end


SafariZone_South_EventScript_Man::
# 30 "data/maps/SafariZone_South/scripts.pory"
	msgbox SafariZone_South_Text_Man, MSGBOX_NPC
	end


SafariZone_South_EventScript_Youngster::
# 35 "data/maps/SafariZone_South/scripts.pory"
	msgbox SafariZone_South_Text_Youngster, MSGBOX_NPC
	end


SafariZone_South_EventScript_ExitAttendant::
# 40 "data/maps/SafariZone_South/scripts.pory"
	lock_faceplayer
# 41 "data/maps/SafariZone_South/scripts.pory"
	goto_if_unset FLAG_GOOD_LUCK_SAFARI_ZONE, SafariZone_South_EventScript_ExitAttendant_2
# 46 "data/maps/SafariZone_South/scripts.pory"
	msgbox SafariZone_South_Text_StillHaveTimeExit, MSGBOX_YESNO
# 47 "data/maps/SafariZone_South/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq SafariZone_South_EventScript_ExitAttendant_5
SafariZone_South_EventScript_ExitAttendant_4:
# 50 "data/maps/SafariZone_South/scripts.pory"
	msgbox SafariZone_South_Text_EnjoyTheRestOfYourAdventure, MSGBOX_DEFAULT
	release_end

SafariZone_South_EventScript_ExitAttendant_2:
# 42 "data/maps/SafariZone_South/scripts.pory"
	setflag FLAG_GOOD_LUCK_SAFARI_ZONE
# 43 "data/maps/SafariZone_South/scripts.pory"
	msgbox SafariZone_South_Text_GoodLuck, MSGBOX_DEFAULT
	release_end

SafariZone_South_EventScript_ExitAttendant_5:
# 48 "data/maps/SafariZone_South/scripts.pory"
	goto SafariZone_South_EventScript_ExitEarly
	goto SafariZone_South_EventScript_ExitAttendant_4


SafariZone_South_EventScript_ExitEarly::
# 55 "data/maps/SafariZone_South/scripts.pory"
	msgbox SafariZone_South_Text_ExitEarlyThankYouForPlaying, MSGBOX_DEFAULT
# 56 "data/maps/SafariZone_South/scripts.pory"
	closemessage
# 57 "data/maps/SafariZone_South/scripts.pory"
	switch VAR_FACING
# 58 "data/maps/SafariZone_South/scripts.pory"
	case DIR_NORTH, SafariZone_South_EventScript_ExitEarly_3
# 62 "data/maps/SafariZone_South/scripts.pory"
	case DIR_EAST, SafariZone_South_EventScript_ExitEarly_4
SafariZone_South_EventScript_ExitEarly_1:
# 67 "data/maps/SafariZone_South/scripts.pory"
	waitmovement 0
# 68 "data/maps/SafariZone_South/scripts.pory"
	setvar VAR_SAFARI_WARP_STATE, SAFARI_WARP_MANUAL_EXIT
# 69 "data/maps/SafariZone_South/scripts.pory"
	safari_exit
# 70 "data/maps/SafariZone_South/scripts.pory"
	warpdoor MAP_ROUTE121_SAFARI_ZONE_ENTRANCE, 2, 5
# 71 "data/maps/SafariZone_South/scripts.pory"
	waitstate
	end

SafariZone_South_EventScript_ExitEarly_3:
# 59 "data/maps/SafariZone_South/scripts.pory"
	applymovement LOCALID_SAFARI_EXIT_ATTENDANT, SafariZone_South_EventScript_ExitEarly_Movement_0
# 60 "data/maps/SafariZone_South/scripts.pory"
	waitmovement 0
# 61 "data/maps/SafariZone_South/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	goto SafariZone_South_EventScript_ExitEarly_1

SafariZone_South_EventScript_ExitEarly_4:
# 63 "data/maps/SafariZone_South/scripts.pory"
	applymovement LOCALID_SAFARI_EXIT_ATTENDANT, SafariZone_South_EventScript_ExitEarly_Movement_1
# 64 "data/maps/SafariZone_South/scripts.pory"
	waitmovement 0
# 65 "data/maps/SafariZone_South/scripts.pory"
	applymovement LOCALID_PLAYER, SafariZone_South_EventScript_ExitEarly_Movement_2
	goto SafariZone_South_EventScript_ExitEarly_1


SafariZone_South_EventScript_ConstructionWorker1::
# 76 "data/maps/SafariZone_South/scripts.pory"
	msgbox SafariZone_South_Text_AreaOffLimits1, MSGBOX_NPC
	end


SafariZone_Southeast_EventScript_ExpansionZoneAttendant::
# 81 "data/maps/SafariZone_South/scripts.pory"
	msgbox SafariZone_Southeast_Text_ExpansionIsFinished, MSGBOX_NPC
	end


SafariZone_South_EventScript_ConstructionWorker2::
# 86 "data/maps/SafariZone_South/scripts.pory"
	msgbox SafariZone_South_Text_AreaOffLimits2, MSGBOX_NPC
	end


SafariZone_Southeast_EventScript_LittleGirl::
# 91 "data/maps/SafariZone_South/scripts.pory"
	msgbox SafariZone_Southeast_Text_LittleGirl, MSGBOX_NPC
	end


SafariZone_Southeast_EventScript_FatMan::
# 96 "data/maps/SafariZone_South/scripts.pory"
	msgbox SafariZone_Southeast_Text_FatMan, MSGBOX_NPC
	end


SafariZone_Southeast_EventScript_RichBoy::
# 101 "data/maps/SafariZone_South/scripts.pory"
	msgbox SafariZone_Southeast_Text_RichBoy, MSGBOX_NPC
	end


SafariZone_Northeast_EventScript_Boy::
# 106 "data/maps/SafariZone_South/scripts.pory"
	msgbox SafariZone_Northeast_Text_Boy, MSGBOX_NPC
	end


SafariZone_Northeast_EventScript_Woman::
# 111 "data/maps/SafariZone_South/scripts.pory"
	msgbox SafariZone_Northeast_Text_Woman, MSGBOX_NPC
	end


SafariZone_Northeast_EventScript_Girl::
# 116 "data/maps/SafariZone_South/scripts.pory"
	msgbox SafariZone_Northeast_Text_Girl, MSGBOX_NPC
	end


# 14 "data/maps/SafariZone_South/scripts.pory"
SafariZone_South_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE_0_Movement_0:
# 14 "data/maps/SafariZone_South/scripts.pory"
	walk_right
# 14 "data/maps/SafariZone_South/scripts.pory"
	step_faster_down
	step_end

# 59 "data/maps/SafariZone_South/scripts.pory"
SafariZone_South_EventScript_ExitEarly_Movement_0:
# 59 "data/maps/SafariZone_South/scripts.pory"
	walk_left
# 59 "data/maps/SafariZone_South/scripts.pory"
	step_faster_right
	step_end

# 63 "data/maps/SafariZone_South/scripts.pory"
SafariZone_South_EventScript_ExitEarly_Movement_1:
# 63 "data/maps/SafariZone_South/scripts.pory"
	walk_down
# 63 "data/maps/SafariZone_South/scripts.pory"
	step_faster_up
	step_end

# 65 "data/maps/SafariZone_South/scripts.pory"
SafariZone_South_EventScript_ExitEarly_Movement_2:
# 65 "data/maps/SafariZone_South/scripts.pory"
	walk_right
# 65 "data/maps/SafariZone_South/scripts.pory"
	step_faster_up
	step_end
