-- bML02048.lua
-- Runs after either explanation by the lobby's staff member for X data and resistances (n_digilff): the player goes
-- back to the choice of explanations, or gets a last page and the talk closes.
mswk202731 = "TALKFONT02/font00/I<25>"
funcOneMessage(mswk202731)
mswk20274 = "TALKFONT02/font01/I<0>"
mswk20275 = "TALKFONT02/font02/I<1>"
mswk20276 = "TALKFONT02/font00/I<2>"
funcChoiceMessage(mswk20274, mswk20275)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02045.lua")
be:DMcase(1)
funcOneMessage(mswk20276)
funcCloseMessage("talk", "n_digilff", "¶Ｘデータ＆テイコウちスタッフ")
be:DMswtEnd()
be:DMrun()
