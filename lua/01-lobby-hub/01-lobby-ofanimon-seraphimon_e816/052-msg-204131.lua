-- bML02106.lua
-- Ends the evolution technique staff member's explanation with a two-line choice: the first line plays the
-- explanation (bML02105) again, the second shows a last page and closes the talk.
mswk204131 = "TALKFONT02/font00/I<216>"
funcOneMessage(mswk204131)
mswk20414 = "TALKFONT02/font01/I<0>"
mswk20415 = "TALKFONT02/font02/I<205>"
mswk20416 = "TALKFONT02/font00/I<235>"
funcChoiceMessage(mswk20414, mswk20415)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02105.lua")
be:DMcase(1)
funcOneMessage(mswk20416)
funcCloseMessage("talk", "n_digilfm", "しんかワザ・スタッフ")
be:DMswtEnd()
be:DMrun()
