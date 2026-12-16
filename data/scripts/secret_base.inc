# 33 "data/scripts/secret_base.pory"

# 34 "data/scripts/secret_base.pory"
	.include "data/text/secret_base_trainers.inc"

SecretBase_EventScript_CheckEntrance::
# 38 "data/scripts/secret_base.pory"
	special GetSecretBaseTypeInFrontOfPlayer
# 39 "data/scripts/secret_base.pory"
	switch VAR_0x8007
# 40 "data/scripts/secret_base.pory"
	case SECRET_BASE_RED_CAVE, SecretBase_EventScript_CheckEntrance_3
# 41 "data/scripts/secret_base.pory"
	case SECRET_BASE_BROWN_CAVE, SecretBase_EventScript_CheckEntrance_3
# 42 "data/scripts/secret_base.pory"
	case SECRET_BASE_BLUE_CAVE, SecretBase_EventScript_CheckEntrance_3
# 43 "data/scripts/secret_base.pory"
	case SECRET_BASE_YELLOW_CAVE, SecretBase_EventScript_CheckEntrance_3
# 49 "data/scripts/secret_base.pory"
	case SECRET_BASE_TREE, SecretBase_EventScript_CheckEntrance_4
# 50 "data/scripts/secret_base.pory"
	case SECRET_BASE_SHRUB, SecretBase_EventScript_CheckEntrance_4
	end

SecretBase_EventScript_CheckEntrance_1:
# 58 "data/scripts/secret_base.pory"
	compare VAR_RESULT, PARTY_SIZE
	goto_if_eq SecretBase_EventScript_CheckEntrance_7
SecretBase_EventScript_CheckEntrance_6:
# 61 "data/scripts/secret_base.pory"
	setfieldeffectargument 0, VAR_RESULT
# 62 "data/scripts/secret_base.pory"
	setorcopyvar VAR_0x8004, VAR_RESULT
# 63 "data/scripts/secret_base.pory"
	special CheckPlayerHasSecretBase
# 64 "data/scripts/secret_base.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq SecretBase_EventScript_CheckEntrance_16
SecretBase_EventScript_CheckEntrance_15:
# 67 "data/scripts/secret_base.pory"
	lockall
# 68 "data/scripts/secret_base.pory"
	bufferpartymonnick STR_VAR_1, VAR_0x8004
# 69 "data/scripts/secret_base.pory"
	switch VAR_0x8007
# 70 "data/scripts/secret_base.pory"
	case SECRET_BASE_TREE, SecretBase_EventScript_CheckEntrance_20
# 71 "data/scripts/secret_base.pory"
	case SECRET_BASE_SHRUB, SecretBase_EventScript_CheckEntrance_21
# 72 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_IndentUseSecretPower, MSGBOX_YESNO
SecretBase_EventScript_CheckEntrance_18:
# 74 "data/scripts/secret_base.pory"
	compare VAR_RESULT, NO
	goto_if_eq SecretBase_EventScript_CheckEntrance_24
SecretBase_EventScript_CheckEntrance_23:
# 77 "data/scripts/secret_base.pory"
	msgbox Text_MonUsedFieldMove, MSGBOX_DEFAULT
# 78 "data/scripts/secret_base.pory"
	closemessage
# 79 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_UseFieldMove
	end

SecretBase_EventScript_CheckEntrance_3:
	checkitem ITEM_HM_ROCK_SMASH
# 0 "data/scripts/secret_base.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq SecretBase_EventScript_CheckEntrance_10
SecretBase_EventScript_CheckEntrance_9:
# 47 "data/scripts/secret_base.pory"
	checkfieldmove FIELD_MOVE_ROCK_SMASH
# 48 "data/scripts/secret_base.pory"
	buffermovename STR_VAR_2, MOVE_ROCK_SMASH
	goto SecretBase_EventScript_CheckEntrance_1

SecretBase_EventScript_CheckEntrance_4:
	checkitem ITEM_HM_CUT
# 0 "data/scripts/secret_base.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq SecretBase_EventScript_CheckEntrance_13
SecretBase_EventScript_CheckEntrance_12:
# 54 "data/scripts/secret_base.pory"
	checkfieldmove FIELD_MOVE_CUT
# 55 "data/scripts/secret_base.pory"
	buffermovename STR_VAR_2, MOVE_CUT
	goto SecretBase_EventScript_CheckEntrance_1

SecretBase_EventScript_CheckEntrance_7:
# 59 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_NoSecretPower
	goto SecretBase_EventScript_CheckEntrance_6

SecretBase_EventScript_CheckEntrance_10:
# 45 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_NoSecretPower
	goto SecretBase_EventScript_CheckEntrance_9

SecretBase_EventScript_CheckEntrance_13:
# 52 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_NoSecretPower
	goto SecretBase_EventScript_CheckEntrance_12

SecretBase_EventScript_CheckEntrance_16:
# 65 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_AlreadyHasSecretBase
	goto SecretBase_EventScript_CheckEntrance_15

SecretBase_EventScript_CheckEntrance_20:
# 70 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_TreeUseSecretPower, MSGBOX_YESNO
	goto SecretBase_EventScript_CheckEntrance_18

SecretBase_EventScript_CheckEntrance_21:
# 71 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_ClumpUseSecretPower, MSGBOX_YESNO
	goto SecretBase_EventScript_CheckEntrance_18

SecretBase_EventScript_CheckEntrance_24:
# 75 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_CancelOnEntrance
	goto SecretBase_EventScript_CheckEntrance_23


SecretBase_EventScript_UseFieldMove::
# 84 "data/scripts/secret_base.pory"
	switch VAR_0x8007
# 85 "data/scripts/secret_base.pory"
	case SECRET_BASE_TREE, SecretBase_EventScript_UseFieldMove_3
# 86 "data/scripts/secret_base.pory"
	case SECRET_BASE_SHRUB, SecretBase_EventScript_UseFieldMove_4
# 87 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_CaveUseSecretPower
SecretBase_EventScript_UseFieldMove_1:
	end

SecretBase_EventScript_UseFieldMove_3:
# 85 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_TreeUseSecretPower
	goto SecretBase_EventScript_UseFieldMove_1

SecretBase_EventScript_UseFieldMove_4:
# 86 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_ShrubUseSecretPower
	goto SecretBase_EventScript_UseFieldMove_1


SecretBase_EventScript_CaveUseSecretPower::
# 93 "data/scripts/secret_base.pory"
	lockall
# 94 "data/scripts/secret_base.pory"
	dofieldeffect FLDEFF_USE_SECRET_POWER_CAVE
# 95 "data/scripts/secret_base.pory"
	waitstate
# 96 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_DiscoveredSmallCavern, MSGBOX_DEFAULT
# 97 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_InitSecretBase
	end


SecretBase_EventScript_TreeUseSecretPower::
# 102 "data/scripts/secret_base.pory"
	lockall
# 103 "data/scripts/secret_base.pory"
	dofieldeffect FLDEFF_USE_SECRET_POWER_TREE
# 104 "data/scripts/secret_base.pory"
	waitstate
# 105 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_VineDroppedDown, MSGBOX_DEFAULT
# 106 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_InitSecretBase
	end


SecretBase_EventScript_ShrubUseSecretPower::
# 111 "data/scripts/secret_base.pory"
	lockall
# 112 "data/scripts/secret_base.pory"
	dofieldeffect FLDEFF_USE_SECRET_POWER_SHRUB
# 113 "data/scripts/secret_base.pory"
	waitstate
# 114 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_DiscoveredSmallEntrance, MSGBOX_DEFAULT
# 115 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_InitSecretBase
	end


SecretBase_EventScript_InitSecretBase::
# 120 "data/scripts/secret_base.pory"
	closemessage
# 121 "data/scripts/secret_base.pory"
	playse SE_EXIT
# 122 "data/scripts/secret_base.pory"
	setvar VAR_INIT_SECRET_BASE, 0
# 123 "data/scripts/secret_base.pory"
	setflag FLAG_HIDE_SECRET_BASE_TRAINER
# 124 "data/scripts/secret_base.pory"
	special SetPlayerSecretBase
# 125 "data/scripts/secret_base.pory"
	special EnterSecretBase
# 126 "data/scripts/secret_base.pory"
	setvar VAR_0x8004, 0
# 127 "data/scripts/secret_base.pory"
	setvar VAR_0x8005, 0
# 128 "data/scripts/secret_base.pory"
	special InitSecretBaseDecorationSprites
# 129 "data/scripts/secret_base.pory"
	setvar VAR_SECRET_BASE_INITIALIZED, 1
# 130 "data/scripts/secret_base.pory"
	waitstate
	end


SecretBase_EventScript_FirstEntrance::
# 135 "data/scripts/secret_base.pory"
	applymovement LOCALID_PLAYER, SecretBase_Movement_EnterBase
# 136 "data/scripts/secret_base.pory"
	waitmovement 0
# 137 "data/scripts/secret_base.pory"
	setvar VAR_INIT_SECRET_BASE, 1
# 138 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_WantToMakeYourSecretBaseHere, MSGBOX_YESNO
# 139 "data/scripts/secret_base.pory"
	compare VAR_RESULT, YES
	goto_if_eq SecretBase_EventScript_FirstEntrance_2
SecretBase_EventScript_FirstEntrance_1:
# 142 "data/scripts/secret_base.pory"
	closemessage
# 143 "data/scripts/secret_base.pory"
	playse SE_EXIT
# 144 "data/scripts/secret_base.pory"
	special ClearAndLeaveSecretBase
	end

SecretBase_EventScript_FirstEntrance_2:
# 140 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_SetAsBase
	goto SecretBase_EventScript_FirstEntrance_1


SecretBase_EventScript_SetAsBase::
# 149 "data/scripts/secret_base.pory"
	closemessage
# 150 "data/scripts/secret_base.pory"
	setflag FLAG_RECEIVED_SECRET_POWER
# 151 "data/scripts/secret_base.pory"
	special EnterNewlyCreatedSecretBase
	end


# 155 "data/scripts/secret_base.pory"
SecretBase_Movement_EnterBase:
# 157 "data/scripts/secret_base.pory"
	walk_up
# 157 "data/scripts/secret_base.pory"
	walk_up
	step_end

SecretBase_EventScript_Enter::
# 161 "data/scripts/secret_base.pory"
	lockall
# 162 "data/scripts/secret_base.pory"
	setvar VAR_INIT_SECRET_BASE, 1
# 163 "data/scripts/secret_base.pory"
	playse SE_EXIT
# 164 "data/scripts/secret_base.pory"
	special IsCurSecretBaseOwnedByAnotherPlayer
# 165 "data/scripts/secret_base.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq SecretBase_EventScript_Enter_2
# 168 "data/scripts/secret_base.pory"
	clearflag FLAG_HIDE_SECRET_BASE_TRAINER
SecretBase_EventScript_Enter_1:
# 170 "data/scripts/secret_base.pory"
	special EnterSecretBase
# 171 "data/scripts/secret_base.pory"
	setvar VAR_SECRET_BASE_INITIALIZED, 0
# 172 "data/scripts/secret_base.pory"
	waitstate
	end

SecretBase_EventScript_Enter_2:
# 166 "data/scripts/secret_base.pory"
	setflag FLAG_HIDE_SECRET_BASE_TRAINER
	goto SecretBase_EventScript_Enter_1


SecretBase_EventScript_AlreadyHasSecretBase::
# 177 "data/scripts/secret_base.pory"
	lockall
# 178 "data/scripts/secret_base.pory"
	special GetSecretBaseNearbyMapName
# 179 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_WouldYouLikeToMoveBases, MSGBOX_YESNO
# 180 "data/scripts/secret_base.pory"
	compare VAR_RESULT, NO
	goto_if_eq SecretBase_EventScript_AlreadyHasSecretBase_2
SecretBase_EventScript_AlreadyHasSecretBase_1:
# 183 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_AllDecorationsWillBeReturned, MSGBOX_YESNO
# 184 "data/scripts/secret_base.pory"
	compare VAR_RESULT, NO
	goto_if_eq SecretBase_EventScript_AlreadyHasSecretBase_5
SecretBase_EventScript_AlreadyHasSecretBase_4:
# 187 "data/scripts/secret_base.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 188 "data/scripts/secret_base.pory"
	special MoveOutOfSecretBaseFromOutside
# 189 "data/scripts/secret_base.pory"
	closemessage
# 190 "data/scripts/secret_base.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 191 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_MovingCompletedUseSecretPower, MSGBOX_YESNO
# 192 "data/scripts/secret_base.pory"
	compare VAR_RESULT, NO
	goto_if_eq SecretBase_EventScript_AlreadyHasSecretBase_8
SecretBase_EventScript_AlreadyHasSecretBase_7:
# 195 "data/scripts/secret_base.pory"
	bufferpartymonnick STR_VAR_1, VAR_0x8004
# 196 "data/scripts/secret_base.pory"
	msgbox Text_MonUsedFieldMove, MSGBOX_DEFAULT
# 197 "data/scripts/secret_base.pory"
	closemessage
# 198 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_UseFieldMove
	end

SecretBase_EventScript_AlreadyHasSecretBase_2:
# 181 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_CancelOnEntrance
	goto SecretBase_EventScript_AlreadyHasSecretBase_1

SecretBase_EventScript_AlreadyHasSecretBase_5:
# 185 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_CancelOnEntrance
	goto SecretBase_EventScript_AlreadyHasSecretBase_4

SecretBase_EventScript_AlreadyHasSecretBase_8:
# 193 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_CancelOnEntrance
	goto SecretBase_EventScript_AlreadyHasSecretBase_7


SecretBase_EventScript_NoSecretPower::
# 203 "data/scripts/secret_base.pory"
	lockall
# 204 "data/scripts/secret_base.pory"
	switch VAR_0x8007
# 205 "data/scripts/secret_base.pory"
	case SECRET_BASE_TREE, SecretBase_EventScript_NoSecretPower_3
# 206 "data/scripts/secret_base.pory"
	case SECRET_BASE_SHRUB, SecretBase_EventScript_NoSecretPower_4
# 207 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_SmallIndentInWall, MSGBOX_DEFAULT
SecretBase_EventScript_NoSecretPower_1:
# 209 "data/scripts/secret_base.pory"
	releaseall
	end

SecretBase_EventScript_NoSecretPower_3:
# 205 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_TreeCanBeClimbed, MSGBOX_DEFAULT
	goto SecretBase_EventScript_NoSecretPower_1

SecretBase_EventScript_NoSecretPower_4:
# 206 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_ClumpOfGrass, MSGBOX_DEFAULT
	goto SecretBase_EventScript_NoSecretPower_1


SecretBase_EventScript_CancelOnEntrance::
# 214 "data/scripts/secret_base.pory"
	closemessage
# 215 "data/scripts/secret_base.pory"
	releaseall
	end


SecretBase_EventScript_SetDecorationFlags::
# 220 "data/scripts/secret_base.pory"
	setflag FLAG_DECORATION_1
# 221 "data/scripts/secret_base.pory"
	setflag FLAG_DECORATION_2
# 222 "data/scripts/secret_base.pory"
	setflag FLAG_DECORATION_3
# 223 "data/scripts/secret_base.pory"
	setflag FLAG_DECORATION_4
# 224 "data/scripts/secret_base.pory"
	setflag FLAG_DECORATION_5
# 225 "data/scripts/secret_base.pory"
	setflag FLAG_DECORATION_6
# 226 "data/scripts/secret_base.pory"
	setflag FLAG_DECORATION_7
# 227 "data/scripts/secret_base.pory"
	setflag FLAG_DECORATION_8
# 228 "data/scripts/secret_base.pory"
	setflag FLAG_DECORATION_9
# 229 "data/scripts/secret_base.pory"
	setflag FLAG_DECORATION_10
# 230 "data/scripts/secret_base.pory"
	setflag FLAG_DECORATION_11
# 231 "data/scripts/secret_base.pory"
	setflag FLAG_DECORATION_12
# 232 "data/scripts/secret_base.pory"
	setflag FLAG_DECORATION_13
# 233 "data/scripts/secret_base.pory"
	setflag FLAG_DECORATION_14
	return


SecretBase_EventScript_InitDecorations::
# 238 "data/scripts/secret_base.pory"
	setvar VAR_0x8004, 0
# 239 "data/scripts/secret_base.pory"
	setvar VAR_0x8005, 0
# 240 "data/scripts/secret_base.pory"
	special InitSecretBaseDecorationSprites
# 241 "data/scripts/secret_base.pory"
	setvar VAR_SECRET_BASE_INITIALIZED, 1
	end


SecretBase_EventScript_SetDecoration::
# 246 "data/scripts/secret_base.pory"
	setvar VAR_0x8005, 0
# 247 "data/scripts/secret_base.pory"
	special SetDecoration
	end


SecretBase_EventScript_PutAwayDecoration::
# 252 "data/scripts/secret_base.pory"
	setvar VAR_0x8004, 0
# 253 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_PutAwayDecorationLoop
	end


SecretBase_EventScript_PutAwayDecorationLoop::
# 258 "data/scripts/secret_base.pory"
	special PutAwayDecorationIteration
# 259 "data/scripts/secret_base.pory"
	compare VAR_RESULT, 1
	goto_if_eq SecretBase_EventScript_PutAwayDecorationLoop_2
# 262 "data/scripts/secret_base.pory"
	addvar VAR_0x8004, 1
# 263 "data/scripts/secret_base.pory"
	compare VAR_0x8005, 0
	goto_if_eq SecretBase_EventScript_PutAwayDecorationLoop_5
SecretBase_EventScript_PutAwayDecorationLoop_4:
# 266 "data/scripts/secret_base.pory"
	removeobject VAR_0x8006
# 267 "data/scripts/secret_base.pory"
	setflag VAR_0x8005
# 268 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_PutAwayDecorationLoop
	end

SecretBase_EventScript_PutAwayDecorationLoop_2:
	end

SecretBase_EventScript_PutAwayDecorationLoop_5:
# 264 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_PutAwayDecorationLoop
	goto SecretBase_EventScript_PutAwayDecorationLoop_4


SecretBase_EventScript_RecordMixTrainer::
# 273 "data/scripts/secret_base.pory"
	special GetSecretBaseOwnerAndState
# 274 "data/scripts/secret_base.pory"
	lock_faceplayer
# 275 "data/scripts/secret_base.pory"
	goto_if_unset FLAG_SYS_GAME_CLEAR, SecretBase_EventScript_RecordMixTrainer_2
# 290 "data/scripts/secret_base.pory"
	compare VAR_RESULT, 1
	goto_if_eq SecretBase_EventScript_RecordMixTrainer_5
# 305 "data/scripts/secret_base.pory"
	switch VAR_0x8004
# 306 "data/scripts/secret_base.pory"
	case 0, SecretBase_EventScript_RecordMixTrainer_21
# 307 "data/scripts/secret_base.pory"
	case 1, SecretBase_EventScript_RecordMixTrainer_22
# 308 "data/scripts/secret_base.pory"
	case 2, SecretBase_EventScript_RecordMixTrainer_23
# 309 "data/scripts/secret_base.pory"
	case 3, SecretBase_EventScript_RecordMixTrainer_24
# 310 "data/scripts/secret_base.pory"
	case 4, SecretBase_EventScript_RecordMixTrainer_25
# 311 "data/scripts/secret_base.pory"
	case 5, SecretBase_EventScript_RecordMixTrainer_26
# 312 "data/scripts/secret_base.pory"
	case 6, SecretBase_EventScript_RecordMixTrainer_27
# 313 "data/scripts/secret_base.pory"
	case 7, SecretBase_EventScript_RecordMixTrainer_28
# 314 "data/scripts/secret_base.pory"
	case 8, SecretBase_EventScript_RecordMixTrainer_29
# 315 "data/scripts/secret_base.pory"
	case 9, SecretBase_EventScript_RecordMixTrainer_30
SecretBase_EventScript_RecordMixTrainer_19:
# 317 "data/scripts/secret_base.pory"
	compare VAR_RESULT, NO
	goto_if_eq SecretBase_EventScript_RecordMixTrainer_44
SecretBase_EventScript_RecordMixTrainer_43:
# 320 "data/scripts/secret_base.pory"
	setvar VAR_RESULT, 1
# 321 "data/scripts/secret_base.pory"
	special SetBattledOwnerFromResult
# 322 "data/scripts/secret_base.pory"
	call Common_EventScript_SaveGame
# 323 "data/scripts/secret_base.pory"
	compare VAR_RESULT, 0
	goto_if_eq SecretBase_EventScript_RecordMixTrainer_47
SecretBase_EventScript_RecordMixTrainer_46:
# 326 "data/scripts/secret_base.pory"
	switch VAR_0x8004
# 327 "data/scripts/secret_base.pory"
	case 0, SecretBase_EventScript_RecordMixTrainer_51
# 328 "data/scripts/secret_base.pory"
	case 1, SecretBase_EventScript_RecordMixTrainer_52
# 329 "data/scripts/secret_base.pory"
	case 2, SecretBase_EventScript_RecordMixTrainer_53
# 330 "data/scripts/secret_base.pory"
	case 3, SecretBase_EventScript_RecordMixTrainer_54
# 331 "data/scripts/secret_base.pory"
	case 4, SecretBase_EventScript_RecordMixTrainer_55
# 332 "data/scripts/secret_base.pory"
	case 5, SecretBase_EventScript_RecordMixTrainer_56
# 333 "data/scripts/secret_base.pory"
	case 6, SecretBase_EventScript_RecordMixTrainer_57
# 334 "data/scripts/secret_base.pory"
	case 7, SecretBase_EventScript_RecordMixTrainer_58
# 335 "data/scripts/secret_base.pory"
	case 8, SecretBase_EventScript_RecordMixTrainer_59
# 336 "data/scripts/secret_base.pory"
	case 9, SecretBase_EventScript_RecordMixTrainer_60
SecretBase_EventScript_RecordMixTrainer_49:
# 338 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_BattleTrainer
	end

SecretBase_EventScript_RecordMixTrainer_2:
# 276 "data/scripts/secret_base.pory"
	switch VAR_0x8004
# 277 "data/scripts/secret_base.pory"
	case 0, SecretBase_EventScript_RecordMixTrainer_9
# 278 "data/scripts/secret_base.pory"
	case 1, SecretBase_EventScript_RecordMixTrainer_10
# 279 "data/scripts/secret_base.pory"
	case 2, SecretBase_EventScript_RecordMixTrainer_11
# 280 "data/scripts/secret_base.pory"
	case 3, SecretBase_EventScript_RecordMixTrainer_12
# 281 "data/scripts/secret_base.pory"
	case 4, SecretBase_EventScript_RecordMixTrainer_13
# 282 "data/scripts/secret_base.pory"
	case 5, SecretBase_EventScript_RecordMixTrainer_14
# 283 "data/scripts/secret_base.pory"
	case 6, SecretBase_EventScript_RecordMixTrainer_15
# 284 "data/scripts/secret_base.pory"
	case 7, SecretBase_EventScript_RecordMixTrainer_16
# 285 "data/scripts/secret_base.pory"
	case 8, SecretBase_EventScript_RecordMixTrainer_17
# 286 "data/scripts/secret_base.pory"
	case 9, SecretBase_EventScript_RecordMixTrainer_18
SecretBase_EventScript_RecordMixTrainer_7:
	release_end

SecretBase_EventScript_RecordMixTrainer_5:
# 291 "data/scripts/secret_base.pory"
	switch VAR_0x8004
# 292 "data/scripts/secret_base.pory"
	case 0, SecretBase_EventScript_RecordMixTrainer_33
# 293 "data/scripts/secret_base.pory"
	case 1, SecretBase_EventScript_RecordMixTrainer_34
# 294 "data/scripts/secret_base.pory"
	case 2, SecretBase_EventScript_RecordMixTrainer_35
# 295 "data/scripts/secret_base.pory"
	case 3, SecretBase_EventScript_RecordMixTrainer_36
# 296 "data/scripts/secret_base.pory"
	case 4, SecretBase_EventScript_RecordMixTrainer_37
# 297 "data/scripts/secret_base.pory"
	case 5, SecretBase_EventScript_RecordMixTrainer_38
# 298 "data/scripts/secret_base.pory"
	case 6, SecretBase_EventScript_RecordMixTrainer_39
# 299 "data/scripts/secret_base.pory"
	case 7, SecretBase_EventScript_RecordMixTrainer_40
# 300 "data/scripts/secret_base.pory"
	case 8, SecretBase_EventScript_RecordMixTrainer_41
# 301 "data/scripts/secret_base.pory"
	case 9, SecretBase_EventScript_RecordMixTrainer_42
SecretBase_EventScript_RecordMixTrainer_31:
	release_end

SecretBase_EventScript_RecordMixTrainer_9:
# 277 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer0PreChampion, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_7

SecretBase_EventScript_RecordMixTrainer_10:
# 278 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer1PreChampion, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_7

SecretBase_EventScript_RecordMixTrainer_11:
# 279 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer2PreChampion, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_7

SecretBase_EventScript_RecordMixTrainer_12:
# 280 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer3PreChampion, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_7

SecretBase_EventScript_RecordMixTrainer_13:
# 281 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer4PreChampion, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_7

SecretBase_EventScript_RecordMixTrainer_14:
# 282 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer5PreChampion, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_7

SecretBase_EventScript_RecordMixTrainer_15:
# 283 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer6PreChampion, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_7

SecretBase_EventScript_RecordMixTrainer_16:
# 284 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer7PreChampion, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_7

SecretBase_EventScript_RecordMixTrainer_17:
# 285 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer8PreChampion, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_7

SecretBase_EventScript_RecordMixTrainer_18:
# 286 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer9PreChampion, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_7

SecretBase_EventScript_RecordMixTrainer_21:
# 306 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer0Intro, MSGBOX_YESNO
	goto SecretBase_EventScript_RecordMixTrainer_19

SecretBase_EventScript_RecordMixTrainer_22:
# 307 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer1Intro, MSGBOX_YESNO
	goto SecretBase_EventScript_RecordMixTrainer_19

SecretBase_EventScript_RecordMixTrainer_23:
# 308 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer2Intro, MSGBOX_YESNO
	goto SecretBase_EventScript_RecordMixTrainer_19

SecretBase_EventScript_RecordMixTrainer_24:
# 309 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer3Intro, MSGBOX_YESNO
	goto SecretBase_EventScript_RecordMixTrainer_19

SecretBase_EventScript_RecordMixTrainer_25:
# 310 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer4Intro, MSGBOX_YESNO
	goto SecretBase_EventScript_RecordMixTrainer_19

SecretBase_EventScript_RecordMixTrainer_26:
# 311 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer5Intro, MSGBOX_YESNO
	goto SecretBase_EventScript_RecordMixTrainer_19

SecretBase_EventScript_RecordMixTrainer_27:
# 312 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer6Intro, MSGBOX_YESNO
	goto SecretBase_EventScript_RecordMixTrainer_19

SecretBase_EventScript_RecordMixTrainer_28:
# 313 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer7Intro, MSGBOX_YESNO
	goto SecretBase_EventScript_RecordMixTrainer_19

SecretBase_EventScript_RecordMixTrainer_29:
# 314 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer8Intro, MSGBOX_YESNO
	goto SecretBase_EventScript_RecordMixTrainer_19

SecretBase_EventScript_RecordMixTrainer_30:
# 315 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer9Intro, MSGBOX_YESNO
	goto SecretBase_EventScript_RecordMixTrainer_19

SecretBase_EventScript_RecordMixTrainer_33:
# 292 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer0PostBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_31

SecretBase_EventScript_RecordMixTrainer_34:
# 293 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer1PostBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_31

SecretBase_EventScript_RecordMixTrainer_35:
# 294 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer2PostBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_31

SecretBase_EventScript_RecordMixTrainer_36:
# 295 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer3PostBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_31

SecretBase_EventScript_RecordMixTrainer_37:
# 296 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer4PostBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_31

SecretBase_EventScript_RecordMixTrainer_38:
# 297 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer5PostBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_31

SecretBase_EventScript_RecordMixTrainer_39:
# 298 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer6PostBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_31

SecretBase_EventScript_RecordMixTrainer_40:
# 299 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer7PostBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_31

SecretBase_EventScript_RecordMixTrainer_41:
# 300 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer8PostBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_31

SecretBase_EventScript_RecordMixTrainer_42:
# 301 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer9PostBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_31

SecretBase_EventScript_RecordMixTrainer_44:
# 318 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_DeclineBattle
	goto SecretBase_EventScript_RecordMixTrainer_43

SecretBase_EventScript_RecordMixTrainer_47:
# 324 "data/scripts/secret_base.pory"
	goto SecretBase_EventScript_DeclineBattle
	goto SecretBase_EventScript_RecordMixTrainer_46

SecretBase_EventScript_RecordMixTrainer_51:
# 327 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer0AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_49

SecretBase_EventScript_RecordMixTrainer_52:
# 328 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer1AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_49

SecretBase_EventScript_RecordMixTrainer_53:
# 329 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer2AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_49

SecretBase_EventScript_RecordMixTrainer_54:
# 330 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer3AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_49

SecretBase_EventScript_RecordMixTrainer_55:
# 331 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer4AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_49

SecretBase_EventScript_RecordMixTrainer_56:
# 332 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer5AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_49

SecretBase_EventScript_RecordMixTrainer_57:
# 333 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer6AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_49

SecretBase_EventScript_RecordMixTrainer_58:
# 334 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer7AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_49

SecretBase_EventScript_RecordMixTrainer_59:
# 335 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer8AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_49

SecretBase_EventScript_RecordMixTrainer_60:
# 336 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer9AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_RecordMixTrainer_49


SecretBase_EventScript_DeclineBattle::
# 343 "data/scripts/secret_base.pory"
	special DeclinedSecretBaseBattle
# 344 "data/scripts/secret_base.pory"
	setvar VAR_RESULT, 0
# 345 "data/scripts/secret_base.pory"
	special SetBattledOwnerFromResult
# 346 "data/scripts/secret_base.pory"
	switch VAR_0x8004
# 347 "data/scripts/secret_base.pory"
	case 0, SecretBase_EventScript_DeclineBattle_3
# 348 "data/scripts/secret_base.pory"
	case 1, SecretBase_EventScript_DeclineBattle_4
# 349 "data/scripts/secret_base.pory"
	case 2, SecretBase_EventScript_DeclineBattle_5
# 350 "data/scripts/secret_base.pory"
	case 3, SecretBase_EventScript_DeclineBattle_6
# 351 "data/scripts/secret_base.pory"
	case 4, SecretBase_EventScript_DeclineBattle_7
# 352 "data/scripts/secret_base.pory"
	case 5, SecretBase_EventScript_DeclineBattle_8
# 353 "data/scripts/secret_base.pory"
	case 6, SecretBase_EventScript_DeclineBattle_9
# 354 "data/scripts/secret_base.pory"
	case 7, SecretBase_EventScript_DeclineBattle_10
# 355 "data/scripts/secret_base.pory"
	case 8, SecretBase_EventScript_DeclineBattle_11
# 356 "data/scripts/secret_base.pory"
	case 9, SecretBase_EventScript_DeclineBattle_12
SecretBase_EventScript_DeclineBattle_1:
	release_end

SecretBase_EventScript_DeclineBattle_3:
# 347 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer0DeclineBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_DeclineBattle_1

SecretBase_EventScript_DeclineBattle_4:
# 348 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer1DeclineBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_DeclineBattle_1

SecretBase_EventScript_DeclineBattle_5:
# 349 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer2DeclineBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_DeclineBattle_1

SecretBase_EventScript_DeclineBattle_6:
# 350 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer3DeclineBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_DeclineBattle_1

SecretBase_EventScript_DeclineBattle_7:
# 351 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer4DeclineBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_DeclineBattle_1

SecretBase_EventScript_DeclineBattle_8:
# 352 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer5DeclineBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_DeclineBattle_1

SecretBase_EventScript_DeclineBattle_9:
# 353 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer6DeclineBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_DeclineBattle_1

SecretBase_EventScript_DeclineBattle_10:
# 354 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer7DeclineBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_DeclineBattle_1

SecretBase_EventScript_DeclineBattle_11:
# 355 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer8DeclineBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_DeclineBattle_1

SecretBase_EventScript_DeclineBattle_12:
# 356 "data/scripts/secret_base.pory"
	msgbox SecretBase_Text_Trainer9DeclineBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_DeclineBattle_1


SecretBase_EventScript_BattleTrainer::
# 362 "data/scripts/secret_base.pory"
	special PrepSecretBaseBattleFlags
# 363 "data/scripts/secret_base.pory"
	setvar VAR_0x8004, SPECIAL_BATTLE_SECRET_BASE
# 364 "data/scripts/secret_base.pory"
	setvar VAR_0x8005, 0
# 365 "data/scripts/secret_base.pory"
	special DoSpecialTrainerBattle
# 366 "data/scripts/secret_base.pory"
	switch VAR_RESULT
# 367 "data/scripts/secret_base.pory"
	case B_OUTCOME_DREW, SecretBase_EventScript_BattleTrainer_3
# 368 "data/scripts/secret_base.pory"
	case B_OUTCOME_WON, SecretBase_EventScript_BattleTrainer_4
# 369 "data/scripts/secret_base.pory"
	case B_OUTCOME_LOST, SecretBase_EventScript_BattleTrainer_5
SecretBase_EventScript_BattleTrainer_1:
# 371 "data/scripts/secret_base.pory"
	special HealPlayerParty
# 372 "data/scripts/secret_base.pory"
	callnative UpdateFollowingPokemon
	release_end

SecretBase_EventScript_BattleTrainer_3:
# 367 "data/scripts/secret_base.pory"
	special DrewSecretBaseBattle
	goto SecretBase_EventScript_BattleTrainer_1

SecretBase_EventScript_BattleTrainer_4:
# 368 "data/scripts/secret_base.pory"
	special WonSecretBaseBattle
	goto SecretBase_EventScript_BattleTrainer_1

SecretBase_EventScript_BattleTrainer_5:
# 369 "data/scripts/secret_base.pory"
	special LostSecretBaseBattle
	goto SecretBase_EventScript_BattleTrainer_1


# 376 "data/scripts/secret_base.pory"

# 377 "data/scripts/secret_base.pory"
	.include "data/scripts/secret_power_tm.inc"

SecretBase_EventScript_DollInteract::
# 381 "data/scripts/secret_base.pory"
	special CheckInteractedWithFriendsDollDecor
	end


SecretBase_EventScript_CushionInteract::
# 386 "data/scripts/secret_base.pory"
	special CheckInteractedWithFriendsCushionDecor
	end


SecretBase_Text_TreeCanBeClimbed:
# 1 "data/scripts/secret_base.pory"
	.string "If some vines drop down, this tree can\n"
	.string "be climbed.$"

SecretBase_Text_TreeUseSecretPower:
# 6 "data/scripts/secret_base.pory"
	.string "If some vines drop down, this tree can\n"
	.string "be climbed.\p"
	.string "Use CUT on the vines?$"

SecretBase_Text_VineDroppedDown:
# 13 "data/scripts/secret_base.pory"
	.string "A thick vine dropped down!$"

SecretBase_Text_ClumpOfGrass:
# 17 "data/scripts/secret_base.pory"
	.string "If this clump of grass can be moved,\n"
	.string "it might be possible to go inside.$"

SecretBase_Text_ClumpUseSecretPower:
# 22 "data/scripts/secret_base.pory"
	.string "If this clump of grass can be moved,\n"
	.string "it might be possible to go inside.\p"
	.string "CUT away the grass?$"

SecretBase_Text_DiscoveredSmallEntrance:
# 29 "data/scripts/secret_base.pory"
	.string "Discovered a small entrance!$"

SecretBase_Text_AllDecorationsWillBeReturned:
# 390 "data/scripts/secret_base.pory"
	.string "All decorations and furniture in your\n"
	.string "SECRET BASE will be returned to your PC.\p"
	.string "Is that okay?$"

SecretBase_Text_WantToRegisterSecretBase:
# 397 "data/scripts/secret_base.pory"
	.string "Do you want to register\n"
	.string "{STR_VAR_1}'s SECRET BASE?$"

SecretBase_Text_AlreadyRegisteredDelete:
# 402 "data/scripts/secret_base.pory"
	.string "This data is already registered.\n"
	.string "Would you like to delete it?$"

SecretBase_Text_TooManyBasesDeleteSome:
# 407 "data/scripts/secret_base.pory"
	.string "Up to 10 locations can be registered.\p"
	.string "Delete a location if you want to\n"
	.string "register another location.$"

SecretBase_Text_RegistrationCompleted:
# 414 "data/scripts/secret_base.pory"
	.string "Registration completed.$"

SecretBase_Text_DataUnregistered:
# 418 "data/scripts/secret_base.pory"
	.string "Data has been unregistered.$"

SecretBase_Text_BootUpPC:
# 422 "data/scripts/secret_base.pory"
	.string "{PLAYER} booted up the PC.$"

SecretBase_Text_WhatWouldYouLikeToDo:
# 426 "data/scripts/secret_base.pory"
	.string "What would you like to do?$"

SecretBase_Text_RegistryInfo:
# 430 "data/scripts/secret_base.pory"
	.string "Once registered, a SECRET BASE will not\n"
	.string "disappear unless the other TRAINER\l"
	.string "moves it to a different location.\p"
	.string "If a SECRET BASE is deleted from the\n"
	.string "registered list, another one may take\l"
	.string "its place.\p"
	.string "Up to ten SECRET BASE locations\n"
	.string "may be registered.$"

SecretBase_Text_BattleTowerShield:
# 443 "data/scripts/secret_base.pory"
	.string "A shield of {STR_VAR_2} that marks winning\n"
	.string "{STR_VAR_1} times in a row at the BATTLE TOWER.$"

SecretBase_Text_ToyTV:
# 448 "data/scripts/secret_base.pory"
	.string "A realistic toy TV. It could be easily\n"
	.string "mistaken for the real thing.$"

SecretBase_Text_SeedotTV:
# 453 "data/scripts/secret_base.pory"
	.string "A toy TV shaped like a SEEDOT.\n"
	.string "It looks ready to roll away on its own…$"

SecretBase_Text_SkittyTV:
# 458 "data/scripts/secret_base.pory"
	.string "A toy TV shaped like a SKITTY.\n"
	.string "It looks ready to stroll away…$"

SecretBase_Text_WouldYouLikeToMoveBases:
# 463 "data/scripts/secret_base.pory"
	.string "You may only make one SECRET BASE.\p"
	.string "Would you like to move from the SECRET\n"
	.string "BASE near {STR_VAR_1}?$"

SecretBase_Text_MovingCompletedUseSecretPower:
# 470 "data/scripts/secret_base.pory"
	.string "Moving completed.\p"
	.string "Would you like to use {STR_VAR_2}?$"
