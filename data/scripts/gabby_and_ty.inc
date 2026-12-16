GabbyAndTy_EventScript_UpdateLocation::
# 12 "data/scripts/gabby_and_ty.pory"
	cleartrainerflag TRAINER_GABBY_AND_TY_3
# 13 "data/scripts/gabby_and_ty.pory"
	specialvar VAR_RESULT, GabbyAndTyGetBattleNum
# 14 "data/scripts/gabby_and_ty.pory"
	switch VAR_RESULT
# 15 "data/scripts/gabby_and_ty.pory"
	case 0, GabbyAndTy_EventScript_UpdateLocation_3
# 16 "data/scripts/gabby_and_ty.pory"
	case 1, GabbyAndTy_EventScript_UpdateLocation_4
# 19 "data/scripts/gabby_and_ty.pory"
	case 2, GabbyAndTy_EventScript_UpdateLocation_5
# 22 "data/scripts/gabby_and_ty.pory"
	case 3, GabbyAndTy_EventScript_UpdateLocation_6
# 25 "data/scripts/gabby_and_ty.pory"
	case 4, GabbyAndTy_EventScript_UpdateLocation_7
# 28 "data/scripts/gabby_and_ty.pory"
	case 5, GabbyAndTy_EventScript_UpdateLocation_8
GabbyAndTy_EventScript_UpdateLocation_1:
	return

GabbyAndTy_EventScript_UpdateLocation_3:
# 15 "data/scripts/gabby_and_ty.pory"
	clearflag FLAG_HIDE_ROUTE_111_GABBY_AND_TY_1
	goto GabbyAndTy_EventScript_UpdateLocation_1

GabbyAndTy_EventScript_UpdateLocation_4:
# 17 "data/scripts/gabby_and_ty.pory"
	clearflag FLAG_HIDE_ROUTE_118_GABBY_AND_TY_1
# 18 "data/scripts/gabby_and_ty.pory"
	setflag FLAG_HIDE_ROUTE_111_GABBY_AND_TY_1
	goto GabbyAndTy_EventScript_UpdateLocation_1

GabbyAndTy_EventScript_UpdateLocation_5:
# 20 "data/scripts/gabby_and_ty.pory"
	clearflag FLAG_HIDE_ROUTE_120_GABBY_AND_TY_1
# 21 "data/scripts/gabby_and_ty.pory"
	setflag FLAG_HIDE_ROUTE_118_GABBY_AND_TY_1
	goto GabbyAndTy_EventScript_UpdateLocation_1

GabbyAndTy_EventScript_UpdateLocation_6:
# 23 "data/scripts/gabby_and_ty.pory"
	clearflag FLAG_HIDE_ROUTE_111_GABBY_AND_TY_2
# 24 "data/scripts/gabby_and_ty.pory"
	setflag FLAG_HIDE_ROUTE_120_GABBY_AND_TY_1
	goto GabbyAndTy_EventScript_UpdateLocation_1

GabbyAndTy_EventScript_UpdateLocation_7:
# 26 "data/scripts/gabby_and_ty.pory"
	clearflag FLAG_HIDE_ROUTE_118_GABBY_AND_TY_2
# 27 "data/scripts/gabby_and_ty.pory"
	setflag FLAG_HIDE_ROUTE_111_GABBY_AND_TY_2
	goto GabbyAndTy_EventScript_UpdateLocation_1

GabbyAndTy_EventScript_UpdateLocation_8:
# 29 "data/scripts/gabby_and_ty.pory"
	clearflag FLAG_HIDE_ROUTE_120_GABBY_AND_TY_2
# 30 "data/scripts/gabby_and_ty.pory"
	setflag FLAG_HIDE_ROUTE_118_GABBY_AND_TY_2
	goto GabbyAndTy_EventScript_UpdateLocation_1


GabbyAndTy_EventScript_GabbyBattle1::
# 36 "data/scripts/gabby_and_ty.pory"
	trainerbattle_double TRAINER_GABBY_AND_TY_1, GabbyAndTy_Text_GabbyPreFirstBattle, GabbyAndTy_Text_GabbyDefeatFirstTime, GabbyAndTy_Text_GabbyNotEnoughMons, GabbyAndTy_EventScript_FirstInterview
# 37 "data/scripts/gabby_and_ty.pory"
	msgbox GabbyAndTy_Text_KeepingAnEyeOutForYou, MSGBOX_DEFAULT
	release_end


GabbyAndTy_EventScript_TyBattle1::
# 42 "data/scripts/gabby_and_ty.pory"
	trainerbattle_double TRAINER_GABBY_AND_TY_1, GabbyAndTy_Text_TyPreFirstBattle, GabbyAndTy_Text_TyDefeatFirstTime, GabbyAndTy_Text_TyNotEnoughMons, GabbyAndTy_EventScript_FirstInterview
# 43 "data/scripts/gabby_and_ty.pory"
	msgbox GabbyAndTy_Text_TyPostBattle, MSGBOX_DEFAULT
	release_end


GabbyAndTy_EventScript_GabbyBattle2::
# 48 "data/scripts/gabby_and_ty.pory"
	trainerbattle_double TRAINER_GABBY_AND_TY_2, GabbyAndTy_Text_GabbyIntro, GabbyAndTy_Text_GabbyDefeat, GabbyAndTy_Text_GabbyNotEnoughMons, GabbyAndTy_EventScript_RequestInterview
# 49 "data/scripts/gabby_and_ty.pory"
	msgbox GabbyAndTy_Text_KeepingAnEyeOutForYou, MSGBOX_DEFAULT
	release_end


GabbyAndTy_EventScript_TyBattle2::
# 54 "data/scripts/gabby_and_ty.pory"
	trainerbattle_double TRAINER_GABBY_AND_TY_2, GabbyAndTy_Text_TyIntro, GabbyAndTy_Text_TyDefeat, GabbyAndTy_Text_TyNotEnoughMons, GabbyAndTy_EventScript_RequestInterview
# 55 "data/scripts/gabby_and_ty.pory"
	msgbox GabbyAndTy_Text_TyPostBattle, MSGBOX_DEFAULT
	release_end


GabbyAndTy_EventScript_GabbyBattle3::
# 60 "data/scripts/gabby_and_ty.pory"
	trainerbattle_double TRAINER_GABBY_AND_TY_3, GabbyAndTy_Text_GabbyIntro, GabbyAndTy_Text_GabbyDefeat, GabbyAndTy_Text_GabbyNotEnoughMons, GabbyAndTy_EventScript_RequestInterview
# 61 "data/scripts/gabby_and_ty.pory"
	msgbox GabbyAndTy_Text_KeepingAnEyeOutForYou, MSGBOX_DEFAULT
	release_end


GabbyAndTy_EventScript_TyBattle3::
# 66 "data/scripts/gabby_and_ty.pory"
	trainerbattle_double TRAINER_GABBY_AND_TY_3, GabbyAndTy_Text_TyIntro, GabbyAndTy_Text_TyDefeat, GabbyAndTy_Text_TyNotEnoughMons, GabbyAndTy_EventScript_RequestInterview
# 67 "data/scripts/gabby_and_ty.pory"
	msgbox GabbyAndTy_Text_TyPostBattle, MSGBOX_DEFAULT
	release_end


GabbyAndTy_EventScript_FirstInterview::
# 72 "data/scripts/gabby_and_ty.pory"
	call GabbyAndTy_EventScript_PrepareInterview
# 73 "data/scripts/gabby_and_ty.pory"
	msgbox GabbyAndTy_Text_WhoAreYouInterview, MSGBOX_YESNO
# 74 "data/scripts/gabby_and_ty.pory"
	goto GabbyAndTy_EventScript_Interview
	end


GabbyAndTy_EventScript_RequestInterview::
# 79 "data/scripts/gabby_and_ty.pory"
	call GabbyAndTy_EventScript_PrepareInterview
	specialvar VAR_RESULT, GabbyAndTyGetLastQuote
# 0 "data/scripts/gabby_and_ty.pory"
	compare VAR_RESULT, 0
	goto_if_eq GabbyAndTy_EventScript_RequestInterview_2
# 83 "data/scripts/gabby_and_ty.pory"
	msgbox GabbyAndTy_Text_QuoteFromLastInterview, MSGBOX_DEFAULT
# 84 "data/scripts/gabby_and_ty.pory"
	specialvar VAR_RESULT, GabbyAndTyGetLastBattleTrivia
# 85 "data/scripts/gabby_and_ty.pory"
	switch VAR_RESULT
# 86 "data/scripts/gabby_and_ty.pory"
	case 0, GabbyAndTy_EventScript_RequestInterview_6
# 87 "data/scripts/gabby_and_ty.pory"
	case 1, GabbyAndTy_EventScript_RequestInterview_7
# 88 "data/scripts/gabby_and_ty.pory"
	case 2, GabbyAndTy_EventScript_RequestInterview_8
# 89 "data/scripts/gabby_and_ty.pory"
	case 3, GabbyAndTy_EventScript_RequestInterview_9
# 90 "data/scripts/gabby_and_ty.pory"
	case 4, GabbyAndTy_EventScript_RequestInterview_10
GabbyAndTy_EventScript_RequestInterview_1:
# 93 "data/scripts/gabby_and_ty.pory"
	goto GabbyAndTy_EventScript_Interview
	end

GabbyAndTy_EventScript_RequestInterview_2:
# 81 "data/scripts/gabby_and_ty.pory"
	msgbox GabbyAndTy_Text_GiveUsAnInterviewThisTime, MSGBOX_YESNO
	goto GabbyAndTy_EventScript_RequestInterview_1

GabbyAndTy_EventScript_RequestInterview_6:
# 86 "data/scripts/gabby_and_ty.pory"
	msgbox GabbyAndTy_Text_InterviewAgain, MSGBOX_YESNO
	goto GabbyAndTy_EventScript_RequestInterview_1

GabbyAndTy_EventScript_RequestInterview_7:
# 87 "data/scripts/gabby_and_ty.pory"
	msgbox GabbyAndTy_Text_YouStompedUsInterviewAgain, MSGBOX_YESNO
	goto GabbyAndTy_EventScript_RequestInterview_1

GabbyAndTy_EventScript_RequestInterview_8:
# 88 "data/scripts/gabby_and_ty.pory"
	msgbox GabbyAndTy_Text_YouThrewABallAtUsInterviewAgain, MSGBOX_YESNO
	goto GabbyAndTy_EventScript_RequestInterview_1

GabbyAndTy_EventScript_RequestInterview_9:
# 89 "data/scripts/gabby_and_ty.pory"
	msgbox GabbyAndTy_Text_CleverItemSkillsInterviewAgain, MSGBOX_YESNO
	goto GabbyAndTy_EventScript_RequestInterview_1

GabbyAndTy_EventScript_RequestInterview_10:
# 90 "data/scripts/gabby_and_ty.pory"
	msgbox GabbyAndTy_Text_WeLookedRespectableInterviewAgain, MSGBOX_YESNO
	goto GabbyAndTy_EventScript_RequestInterview_1


GabbyAndTy_EventScript_PrepareInterview::
# 98 "data/scripts/gabby_and_ty.pory"
	special GabbyAndTyBeforeInterview
# 99 "data/scripts/gabby_and_ty.pory"
	special GetGabbyAndTyLocalIds
# 100 "data/scripts/gabby_and_ty.pory"
	switch VAR_FACING
# 101 "data/scripts/gabby_and_ty.pory"
	case DIR_NORTH, GabbyAndTy_EventScript_PrepareInterview_3
# 102 "data/scripts/gabby_and_ty.pory"
	case DIR_SOUTH, GabbyAndTy_EventScript_PrepareInterview_4
# 105 "data/scripts/gabby_and_ty.pory"
	case DIR_EAST, GabbyAndTy_EventScript_PrepareInterview_5
GabbyAndTy_EventScript_PrepareInterview_1:
# 109 "data/scripts/gabby_and_ty.pory"
	waitmovement 0
# 110 "data/scripts/gabby_and_ty.pory"
	goto_if_set FLAG_TEMP_SKIP_GABBY_INTERVIEW, GabbyAndTy_EventScript_PrepareInterview_7
	return

GabbyAndTy_EventScript_PrepareInterview_3:
# 101 "data/scripts/gabby_and_ty.pory"
	applymovement VAR_0x8004, Common_Movement_StepDown
	goto GabbyAndTy_EventScript_PrepareInterview_1

GabbyAndTy_EventScript_PrepareInterview_4:
# 103 "data/scripts/gabby_and_ty.pory"
	applymovement VAR_0x8004, Common_Movement_StepUp
# 104 "data/scripts/gabby_and_ty.pory"
	applymovement VAR_0x8005, Common_Movement_StepFasterUp
	goto GabbyAndTy_EventScript_PrepareInterview_1

GabbyAndTy_EventScript_PrepareInterview_5:
# 106 "data/scripts/gabby_and_ty.pory"
	applymovement VAR_0x8004, Common_Movement_StepLeft
# 107 "data/scripts/gabby_and_ty.pory"
	applymovement VAR_0x8005, Common_Movement_StepFasterLeft
	goto GabbyAndTy_EventScript_PrepareInterview_1

GabbyAndTy_EventScript_PrepareInterview_7:
# 111 "data/scripts/gabby_and_ty.pory"
	msgbox GabbyAndTy_Text_KeepingAnEyeOutForYou, MSGBOX_DEFAULT
	release_end


GabbyAndTy_EventScript_Interview::
# 118 "data/scripts/gabby_and_ty.pory"
	compare VAR_RESULT, NO
	goto_if_eq GabbyAndTy_EventScript_Interview_2
GabbyAndTy_EventScript_Interview_1:
# 121 "data/scripts/gabby_and_ty.pory"
	msgbox GabbyAndTy_Text_DescribeYourFeelings, MSGBOX_DEFAULT
# 122 "data/scripts/gabby_and_ty.pory"
	setvar VAR_0x8004, EASY_CHAT_TYPE_GABBY_AND_TY
# 123 "data/scripts/gabby_and_ty.pory"
	call Common_ShowEasyChatScreen
# 124 "data/scripts/gabby_and_ty.pory"
	lock_faceplayer
# 125 "data/scripts/gabby_and_ty.pory"
	compare VAR_RESULT, 0
	goto_if_eq GabbyAndTy_EventScript_Interview_5
GabbyAndTy_EventScript_Interview_4:
# 128 "data/scripts/gabby_and_ty.pory"
	msgbox GabbyAndTy_Text_PerfectWellBeSeeingYou, MSGBOX_DEFAULT
# 129 "data/scripts/gabby_and_ty.pory"
	special GabbyAndTyAfterInterview
# 130 "data/scripts/gabby_and_ty.pory"
	setflag FLAG_TEMP_SKIP_GABBY_INTERVIEW
	release_end

GabbyAndTy_EventScript_Interview_2:
# 119 "data/scripts/gabby_and_ty.pory"
	goto GabbyAndTy_EventScript_DontGiveUpKeepingEyeOut
	goto GabbyAndTy_EventScript_Interview_1

GabbyAndTy_EventScript_Interview_5:
# 126 "data/scripts/gabby_and_ty.pory"
	goto GabbyAndTy_EventScript_DontGiveUpKeepingEyeOut
	goto GabbyAndTy_EventScript_Interview_4


GabbyAndTy_EventScript_DontGiveUpKeepingEyeOut::
# 135 "data/scripts/gabby_and_ty.pory"
	msgbox GabbyAndTy_Text_DontGiveUpKeepingEyeOut, MSGBOX_DEFAULT
# 136 "data/scripts/gabby_and_ty.pory"
	setflag FLAG_TEMP_SKIP_GABBY_INTERVIEW
	release_end

