-- bML02017.lua
-- Question after an explanation by the lobby's HP and MP staff member (n_digilff): the first answer returns to the
-- choice of topics in bML02013, the second shows a last page and closes the talk.
mswk202011 = "TALKFONT02/font00/I<25>"
funcOneMessage(mswk202011)
mswk20202 = "TALKFONT02/font01/I<0>"
mswk20203 = "TALKFONT02/font02/I<1>"
mswk20204 = "TALKFONT02/font00/I<2>"
funcChoiceMessage(mswk20202, mswk20203)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02013.lua")
be:DMcase(1)
funcOneMessage(mswk20204)
funcCloseMessage("talk", "n_digilff", "ＨＰ＆ＭＰスタッフ")
be:DMswtEnd()
be:DMrun()
