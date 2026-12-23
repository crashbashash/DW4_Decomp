-- bML02038.lua
-- Choice of topics in the talk with the lobby's basic parameter staff member (n_digilff): after one page the player
-- picks Strength, Defense, Wisdom and Spirit, or Speed, and the script with that explanation runs (bML02039 to
-- bML02042). Reached from the opening question bML02037 and again from bML02043 after each explanation.
mswk202521 = "TALKFONT02/font00/I<3>"
funcOneMessage(mswk202521)
-- The four topics in order: Strength, Defense, Wisdom and Spirit together, Speed.
mswk20253 = "TALKFONT02/font01/I<84>"
mswk20254 = "TALKFONT02/font02/I<85>"
mswk20255 = "TALKFONT02/font03/I<86>"
mswk20256 = "TALKFONT02/font04/I<87>"
funcChoiceMessage(mswk20253, mswk20254, mswk20255, mswk20256)
-- Goes on by the line the player chose, counted from 0; each case runs the explanation of that topic.
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02039.lua")
be:DMcase(1)
be:DMsetLua("bML02040.lua")
be:DMcase(2)
be:DMsetLua("bML02041.lua")
be:DMcase(3)
be:DMsetLua("bML02042.lua")
be:DMswtEnd()
be:DMrun()
