-- bML02044.lua
-- Opening choice of the lobby talk with the staff member for X data and resistances (n_digilff): the first line leads
-- to the choice of two explanations, the second shows a last page and closes the talk.
mswk20265 = "TALKFONT02/font01/I<0>"
mswk20266 = "TALKFONT02/font02/I<1>"
mswk20267 = "TALKFONT02/font00/I<2>"
funcChoiceMessage(mswk20265, mswk20266)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02045.lua")
be:DMcase(1)
funcOneMessage(mswk20267)
funcCloseMessage("talk", "n_digilff", "¶Ｘデータ＆テイコウちスタッフ")
be:DMswtEnd()
be:DMrun()
