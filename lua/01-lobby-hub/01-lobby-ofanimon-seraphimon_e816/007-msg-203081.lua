-- bML02062.lua
-- Topic menu in the lobby talk with the staff member for equipping abilities and chips (n_digilff): shows a page and
-- offers four topics on ability chips, namely equipping them, where they can be equipped, powering them up, and what
-- happens when the equipped item is changed. Each choice runs its explanation, bML02063 to bML02066.

-- The page before the choices. The other topic menus of the lobby staff show this same text; its wording is not given
-- here.
mswk203081 = "TALKFONT02/font00/I<3>"
funcOneMessage(mswk203081)
mswk20309 = "TALKFONT02/font01/I<140>"
mswk20310 = "TALKFONT02/font02/I<141>"
mswk20311 = "TALKFONT02/font03/I<142>"
mswk20312 = "TALKFONT02/font04/I<143>"
funcChoiceMessage(mswk20309, mswk20310, mswk20311, mswk20312)
-- Goes on by the line the player chose, counted from 0. A cancelled choice (-1) has no case here.
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02063.lua")
be:DMcase(1)
be:DMsetLua("bML02064.lua")
be:DMcase(2)
be:DMsetLua("bML02065.lua")
be:DMcase(3)
be:DMsetLua("bML02066.lua")
be:DMswtEnd()
be:DMrun()
