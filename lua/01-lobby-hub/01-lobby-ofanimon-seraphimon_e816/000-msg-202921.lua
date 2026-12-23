-- bML02055.lua
-- Topic menu in the lobby talk with the equipment staff member (n_digilff): shows a page and offers four topics,
-- namely the Weapon Slot, the Armor Slot, the Sub Slot and equipping weapon units. Each choice runs the script with
-- its explanation, bML02056 to bML02059.

-- The page before the choices. The other topic menus of the lobby staff show this same text; its wording is not given
-- here.
mswk202921 = "TALKFONT02/font00/I<3>"
funcOneMessage(mswk202921)
mswk20293 = "TALKFONT02/font01/I<126>"
mswk20294 = "TALKFONT02/font02/I<127>"
mswk20295 = "TALKFONT02/font03/I<128>"
mswk20296 = "TALKFONT02/font04/I<129>"
funcChoiceMessage(mswk20293, mswk20294, mswk20295, mswk20296)
-- Goes on by the line the player chose, counted from 0. A cancelled choice (-1) has no case here.
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02056.lua")
be:DMcase(1)
be:DMsetLua("bML02057.lua")
be:DMcase(2)
be:DMsetLua("bML02058.lua")
be:DMcase(3)
be:DMsetLua("bML02059.lua")
be:DMswtEnd()
be:DMrun()
