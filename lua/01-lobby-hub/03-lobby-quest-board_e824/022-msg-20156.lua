-- bML01053.lua
-- Part of the talk with n_digilfm, with the same two answers as bML01052.lua: the first runs quest08stop.lua, which
-- is empty in this stage; the second gets one page in reply and ends the talk.
mswk20156 = "TALKFONT02/font01/I<94>"
mswk20157 = "TALKFONT02/font02/I<76>"
mswk20158 = "TALKFONT02/font00/I<95>"
funcChoiceMessage(mswk20156, mswk20157)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("quest08stop.lua")
be:DMcase(1)
funcOneMessage(mswk20158)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
