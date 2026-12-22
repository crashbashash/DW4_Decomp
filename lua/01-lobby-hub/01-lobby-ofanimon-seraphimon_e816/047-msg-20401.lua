-- bML02101.lua
-- Opening choice in the talk with the ability chip staff member (n_digilff) in the lobby: the first line goes on to
-- the next part of the talk, the second shows a last page and closes it.
mswk20401 = "TALKFONT02/font01/I<0>"
mswk20402 = "TALKFONT02/font02/I<205>"
mswk20403 = "TALKFONT02/font00/I<230>"
funcChoiceMessage(mswk20401, mswk20402)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02102.lua")
be:DMcase(1)
funcOneMessage(mswk20403)
funcCloseMessage("talk", "n_digilff", "アビリティ・チップ・スタッフ")
be:DMswtEnd()
be:DMrun()
