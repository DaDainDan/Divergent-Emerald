SlateportCity_PokemonFanClub_EventScript_SwaggerTutor::
# 2 "data/scripts/move_tutors.pory"
	lock_faceplayer
# 3 "data/scripts/move_tutors.pory"
	move_tutor MOVE_FALSE_SWIPE, MoveTutor_Text_SwaggerTeach, MoveTutor_Text_SwaggerWhichMon, MoveTutor_Text_SwaggerDeclined, MoveTutor_Text_SwaggerTaught
	end


MauvilleCity_EventScript_RolloutTutor::
# 8 "data/scripts/move_tutors.pory"
	lock_faceplayer
# 9 "data/scripts/move_tutors.pory"
	move_tutor MOVE_STOCKPILE, MoveTutor_Text_RolloutTeach, MoveTutor_Text_RolloutWhichMon, MoveTutor_Text_RolloutDeclined, MoveTutor_Text_RolloutTaught
	end


VerdanturfTown_PokemonCenter_1F_EventScript_FuryCutterTutor::
# 14 "data/scripts/move_tutors.pory"
	lock_faceplayer
# 15 "data/scripts/move_tutors.pory"
	move_tutor MOVE_BERRY_TOSS, MoveTutor_Text_FuryCutterTeach, MoveTutor_Text_FuryCutterWhichMon, MoveTutor_Text_FuryCutterDeclined, MoveTutor_Text_FuryCutterTaught
	end


LavaridgeTown_House_EventScript_MimicTutor::
# 20 "data/scripts/move_tutors.pory"
	lock_faceplayer
# 21 "data/scripts/move_tutors.pory"
	move_tutor MOVE_SWALLOW, MoveTutor_MimicTeach, MoveTutor_Text_MimicWhichMon, MoveTutor_MimicDeclined, MoveTutor_Text_MimicTaught
	end


FallarborTown_Mart_EventScript_MetronomeTutor::
# 26 "data/scripts/move_tutors.pory"
	lock_faceplayer
# 27 "data/scripts/move_tutors.pory"
	move_tutor MOVE_EXPEND, MoveTutor_Text_MetronomeTeach, MoveTutor_Text_MetronomeWhichMon, MoveTutor_Text_MetronomeDeclined, MoveTutor_Text_MetronomeTaught
	end


FortreeCity_House2_EventScript_SleepTalkTutor::
# 32 "data/scripts/move_tutors.pory"
	lock_faceplayer
# 33 "data/scripts/move_tutors.pory"
	move_tutor MOVE_SLEEP_TALK, MoveTutor_Text_SleepTalkTeach, MoveTutor_Text_SleepTalkWhichMon, MoveTutor_Text_SleepTalkDeclined, MoveTutor_Text_SleepTalkTaught
	end


LilycoveCity_DepartmentStoreRooftop_EventScript_SubstituteTutor::
# 38 "data/scripts/move_tutors.pory"
	lock_faceplayer
# 39 "data/scripts/move_tutors.pory"
	msgbox MoveTutor_Text_SubstituteTaught, MSGBOX_DEFAULT
# 40 "data/scripts/move_tutors.pory"
	release_end
# 41 "data/scripts/move_tutors.pory"
	move_tutor MOVE_SUBSTITUTE, MoveTutor_Text_SubstituteTeach, MoveTutor_Text_SubstituteWhichMon, MoveTutor_Text_SubstituteDeclined, MoveTutor_Text_SubstituteTaught, FLAG_MOVE_TUTOR_TAUGHT_SUBSTITUTE
	end


MossdeepCity_EventScript_DynamicPunchTutor::
# 46 "data/scripts/move_tutors.pory"
	lock_faceplayer
# 47 "data/scripts/move_tutors.pory"
	msgbox MoveTutor_Text_DynamicPunchTaught, MSGBOX_DEFAULT
# 48 "data/scripts/move_tutors.pory"
	release_end
# 49 "data/scripts/move_tutors.pory"
	move_tutor MOVE_DYNAMIC_PUNCH, MoveTutor_Text_DynamicPunchTeach, MoveTutor_Text_DynamicPunchWhichMon, MoveTutor_Text_DynamicPunchDeclined, MoveTutor_Text_DynamicPunchTaught, FLAG_MOVE_TUTOR_TAUGHT_DYNAMICPUNCH
	end


SootopolisCity_PokemonCenter_1F_EventScript_DoubleEdgeTutor::
# 54 "data/scripts/move_tutors.pory"
	lock_faceplayer
# 55 "data/scripts/move_tutors.pory"
	msgbox MoveTutor_Text_DoubleEdgeTaught, MSGBOX_DEFAULT
# 56 "data/scripts/move_tutors.pory"
	release_end
# 57 "data/scripts/move_tutors.pory"
	move_tutor MOVE_DOUBLE_EDGE, MoveTutor_Text_DoubleEdgeTeach, MoveTutor_Text_DoubleEdgeWhichMon, MoveTutor_Text_DoubleEdgeDeclined, MoveTutor_Text_DoubleEdgeTaught, FLAG_MOVE_TUTOR_TAUGHT_DOUBLE_EDGE
	end


PacifidlogTown_PokemonCenter_1F_EventScript_ExplosionTutor::
# 62 "data/scripts/move_tutors.pory"
	lock_faceplayer
# 63 "data/scripts/move_tutors.pory"
	msgbox MoveTutor_Text_ExplosionTaught, MSGBOX_DEFAULT
# 64 "data/scripts/move_tutors.pory"
	release_end
# 65 "data/scripts/move_tutors.pory"
	move_tutor MOVE_EXPLOSION, MoveTutor_Text_ExplosionTeach, MoveTutor_Text_ExplosionWhichMon, MoveTutor_Text_ExplosionDeclined, MoveTutor_Text_ExplosionTaught, FLAG_MOVE_TUTOR_TAUGHT_EXPLOSION
	end


MoveTutor_EventScript_OpenBox::
# 76 "data/scripts/move_tutors.pory"
	chooseboxmon SELECT_PC_MON_MOVE_TUTOR
# 77 "data/scripts/move_tutors.pory"
	waitstate
# 78 "data/scripts/move_tutors.pory"
	lock_faceplayer
	return


MoveTutor_EventScript_CanOnlyBeLearnedOnce::
	return


MoveTutor_AfterChooseBoxMon::
# 88 "data/scripts/move_tutors.pory"
	waitstate
# 89 "data/scripts/move_tutors.pory"
	special CanTeachMoveBoxMon
# 90 "data/scripts/move_tutors.pory"
	waitstate
	return

