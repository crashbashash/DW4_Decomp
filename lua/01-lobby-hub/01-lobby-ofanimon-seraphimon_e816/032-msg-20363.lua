-- bML02086.lua
-- Opening choice in the talk with the MP technique and parameter staff member (n_digilff) in the lobby: the first
-- line leads to the choice of topics, the second shows a last page and closes the talk.
mswk20363 = "TALKFONT02/font01/I<0>"
mswk20364 = "TALKFONT02/font02/I<1>"
mswk20365 = "TALKFONT02/font00/I<2>"
funcChoiceMessage(mswk20363, mswk20364)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02087.lua")
be:DMcase(1)
funcOneMessage(mswk20365)
funcCloseMessage("talk", "n_digilff", "ＭＰワザ＆パラメータ・スタッフ")
be:DMswtEnd()
be:DMrun()
