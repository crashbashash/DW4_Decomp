-- bML02045.lua
-- Choice of topics in the lobby talk with the staff member for X data and resistances (n_digilff): after one page the
-- player picks X data (bML02046) or resistances (bML02047). Reached from the opening choice bML02044 and again from
-- bML02048 after each explanation.
mswk202681 = "TALKFONT02/font00/I<3>"
funcOneMessage(mswk202681)
mswk20269 = "TALKFONT02/font01/I<105>"
mswk20270 = "TALKFONT02/font02/I<106>"
funcChoiceMessage(mswk20269, mswk20270)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
-- First line: the explanation of X data.
be:DMcase(0)
be:DMsetLua("bML02046.lua")
-- Second line: the explanation of resistances.
be:DMcase(1)
be:DMsetLua("bML02047.lua")
be:DMswtEnd()
be:DMrun()
