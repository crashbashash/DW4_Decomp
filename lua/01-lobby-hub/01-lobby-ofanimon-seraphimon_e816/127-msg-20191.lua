-- bML02012.lua
-- Opening question of the HP and MP staff member (n_digilff) in the lobby: the first answer leads to the choice of
-- topics in bML02013, the second shows a last page and closes the talk.
mswk20191 = "TALKFONT02/font01/I<0>"
mswk20192 = "TALKFONT02/font02/I<1>"
mswk20193 = "TALKFONT02/font00/I<2>"
funcChoiceMessage(mswk20191, mswk20192)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02013.lua")
be:DMcase(1)
funcOneMessage(mswk20193)
funcCloseMessage("talk", "n_digilff", "ＨＰ＆ＭＰスタッフ")
be:DMswtEnd()
be:DMrun()
