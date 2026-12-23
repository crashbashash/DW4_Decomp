-- bML02008.lua
-- Choice of topics in the talk with the lobby's gate staff member (n_digilfm): after one page the player picks going
-- to a different server (bML02009) or coming back from one (bML02010).
mswk201821 = "TALKFONT02/font00/I<3>"
funcOneMessage(mswk201821)
mswk20183 = "TALKFONT02/font01/I<15>"
mswk20184 = "TALKFONT02/font02/I<16>"
funcChoiceMessage(mswk20183, mswk20184)
-- Goes on by the line chosen by the player who is talking: 0 is going to another server, 1 is coming back.
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02009.lua")
be:DMcase(1)
be:DMsetLua("bML02010.lua")
be:DMswtEnd()
be:DMrun()
