Route111_EventScript_SecretPowerMan::
# 51 "data/scripts/secret_power_tm.pory"
	lock_faceplayer
# 52 "data/scripts/secret_power_tm.pory"
	msgbox Route111_Text_MakingRoomUseTMToMakeYourOwn, MSGBOX_YESNO
# 53 "data/scripts/secret_power_tm.pory"
	compare VAR_RESULT, NO
	goto_if_eq Route111_EventScript_SecretPowerMan_2
# 57 "data/scripts/secret_power_tm.pory"
	giveitem ITEM_LEFTOVERS
# 58 "data/scripts/secret_power_tm.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq Route111_EventScript_SecretPowerMan_5
# 62 "data/scripts/secret_power_tm.pory"
	msgbox Route111_Text_ExplainSecretPower, MSGBOX_DEFAULT
# 63 "data/scripts/secret_power_tm.pory"
	closemessage
# 64 "data/scripts/secret_power_tm.pory"
	setflag FLAG_RECEIVED_SECRET_POWER
# 65 "data/scripts/secret_power_tm.pory"
	switch VAR_FACING
# 66 "data/scripts/secret_power_tm.pory"
	case DIR_WEST, Route111_EventScript_SecretPowerMan_9
# 67 "data/scripts/secret_power_tm.pory"
	case DIR_EAST, Route111_EventScript_SecretPowerMan_9
# 68 "data/scripts/secret_power_tm.pory"
	case DIR_NORTH, Route111_EventScript_SecretPowerMan_10
Route111_EventScript_SecretPowerMan_7:
# 70 "data/scripts/secret_power_tm.pory"
	waitmovement 0
# 71 "data/scripts/secret_power_tm.pory"
	removeobject VAR_LAST_TALKED
	release_end

Route111_EventScript_SecretPowerMan_2:
# 54 "data/scripts/secret_power_tm.pory"
	msgbox Route111_Text_DontWantThis, MSGBOX_DEFAULT
	release_end

Route111_EventScript_SecretPowerMan_5:
# 59 "data/scripts/secret_power_tm.pory"
	msgbox Route111_Text_DontHaveAnyRoom, MSGBOX_DEFAULT
	release_end

Route111_EventScript_SecretPowerMan_9:
# 67 "data/scripts/secret_power_tm.pory"
	applymovement VAR_LAST_TALKED, Route111_EventScript_SecretPowerMan_Movement_0
	goto Route111_EventScript_SecretPowerMan_7

Route111_EventScript_SecretPowerMan_10:
# 68 "data/scripts/secret_power_tm.pory"
	applymovement VAR_LAST_TALKED, Route111_EventScript_SecretPowerMan_Movement_1
	goto Route111_EventScript_SecretPowerMan_7


# 67 "data/scripts/secret_power_tm.pory"
Route111_EventScript_SecretPowerMan_Movement_0:
# 67 "data/scripts/secret_power_tm.pory"
	walk_down
# 67 "data/scripts/secret_power_tm.pory"
	walk_down
# 67 "data/scripts/secret_power_tm.pory"
	walk_down
# 67 "data/scripts/secret_power_tm.pory"
	walk_down
# 67 "data/scripts/secret_power_tm.pory"
	walk_down
# 67 "data/scripts/secret_power_tm.pory"
	walk_left
# 67 "data/scripts/secret_power_tm.pory"
	walk_left
# 67 "data/scripts/secret_power_tm.pory"
	walk_left
# 67 "data/scripts/secret_power_tm.pory"
	walk_left
# 67 "data/scripts/secret_power_tm.pory"
	walk_down
# 67 "data/scripts/secret_power_tm.pory"
	walk_down
	step_end

# 68 "data/scripts/secret_power_tm.pory"
Route111_EventScript_SecretPowerMan_Movement_1:
# 68 "data/scripts/secret_power_tm.pory"
	walk_left
# 68 "data/scripts/secret_power_tm.pory"
	walk_down
# 68 "data/scripts/secret_power_tm.pory"
	walk_down
# 68 "data/scripts/secret_power_tm.pory"
	walk_down
# 68 "data/scripts/secret_power_tm.pory"
	walk_down
# 68 "data/scripts/secret_power_tm.pory"
	walk_down
# 68 "data/scripts/secret_power_tm.pory"
	walk_left
# 68 "data/scripts/secret_power_tm.pory"
	walk_left
# 68 "data/scripts/secret_power_tm.pory"
	walk_left
# 68 "data/scripts/secret_power_tm.pory"
	walk_down
# 68 "data/scripts/secret_power_tm.pory"
	walk_down
	step_end

Route111_Text_MakingRoomUseTMToMakeYourOwn:
# 1 "data/scripts/secret_power_tm.pory"
	.string "What's that?\n"
	.string "What am I doing?\p"
	.string "I'm thinking about making my own room\n"
	.string "here using a POKéMON move.\p"
	.string "I know! I'll give you this TM.\n"
	.string "Will you use it to make your own room?$"

Route111_Text_ExplainSecretPower:
# 12 "data/scripts/secret_power_tm.pory"
	.string "Find a big tree that looks like it might\n"
	.string "drop some vines.\p"
	.string "Use SECRET POWER in front of the tree.\n"
	.string "Some vines should get free and drop\l"
	.string "down, so you can climb the tree.\p"
	.string "You'll find a lot of space for putting\n"
	.string "your favorite things.\p"
	.string "It'll be your own secret room…\n"
	.string "A SECRET BASE!\p"
	.string "You should make one, too.\p"
	.string "Another thing, you don't always have\n"
	.string "to make your SECRET BASE in a tree.\p"
	.string "Try using SECRET POWER on rock walls\n"
	.string "that have small indents in them.\p"
	.string "I'm going to look for other places, too.\n"
	.string "Okay, bye!$"

Route111_Text_DontWantThis:
# 38 "data/scripts/secret_power_tm.pory"
	.string "Oh, you don't want this?\n"
	.string "If you change your mind, tell me, okay?$"

Route111_Text_DontHaveAnyRoom:
# 43 "data/scripts/secret_power_tm.pory"
	.string "Oh, you don't have any room for this.\p"
	.string "I'll hold on to it, so come back for it\n"
	.string "another time, okay?$"
