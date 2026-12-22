-- bML02104.lua
-- Offers a two-line choice in the talk with the evolution technique staff member: the first line starts the
-- explanation (bML02105), the second shows one page and closes the talk.
mswk20409 = "TALKFONT02/font01/I<0>"
mswk20410 = "TALKFONT02/font02/I<205>"
mswk20411 = "TALKFONT02/font00/I<235>"
funcChoiceMessage(mswk20409, mswk20410)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02105.lua")
be:DMcase(1)
funcOneMessage(mswk20411)
funcCloseMessage("talk", "n_digilfm", "しんかワザ・スタッフ")
be:DMswtEnd()
be:DMrun()
