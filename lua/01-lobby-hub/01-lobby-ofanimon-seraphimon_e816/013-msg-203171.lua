-- bML02067.lua
-- Follows an answer of the ability and chip equipment staff member (n_digilff): shows a page and offers two choices.
-- The first returns to the menu of topics, the second shows a last page and closes the talk.
mswk203171 = "TALKFONT02/font00/I<25>"
funcOneMessage(mswk203171)
mswk20318 = "TALKFONT02/font01/I<0>"
mswk20319 = "TALKFONT02/font02/I<1>"
mswk20320 = "TALKFONT02/font00/I<2>"
funcChoiceMessage(mswk20318, mswk20319)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02062.lua")
be:DMcase(1)
funcOneMessage(mswk20320)
funcCloseMessage("talk", "n_digilff", "アビリティ・チップそうびスタッフ")
be:DMswtEnd()
be:DMrun()
