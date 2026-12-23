-- bML02050.lua
-- Choice of topics in the lobby talk with the Digi-Lab staff member (n_digilfm): after one page the player picks what
-- the Digi-Lab is for (bML02051) or the conditions for digivolving (bML02052). Reached from the opening choice
-- bML02049 and again from bML02053 after each explanation.
mswk202801 = "TALKFONT02/font00/I<3>"
funcOneMessage(mswk202801)
mswk20281 = "TALKFONT02/font01/I<113>"
mswk20282 = "TALKFONT02/font02/I<114>"
funcChoiceMessage(mswk20281, mswk20282)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
-- First line: what the Digi-Lab is for.
be:DMcase(0)
be:DMsetLua("bML02051.lua")
-- Second line: the conditions for digivolving.
be:DMcase(1)
be:DMsetLua("bML02052.lua")
be:DMswtEnd()
be:DMrun()
