-- bML02030.lua
-- Choice in the talk with the staff member for level, HP and MP: the first answer goes on to the list of topics, the
-- second shows a last page and closes the talk.
mswk20233 = "TALKFONT02/font01/I<0>"
mswk20234 = "TALKFONT02/font02/I<1>"
mswk20235 = "TALKFONT02/font00/I<2>"
funcChoiceMessage(mswk20233, mswk20234)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02031.lua")
be:DMcase(1)
funcOneMessage(mswk20235)
funcCloseMessage("talk", "n_digilfm", "レベル＆ＨＰ＆ＭＰスタッフ")
be:DMswtEnd()
be:DMrun()
