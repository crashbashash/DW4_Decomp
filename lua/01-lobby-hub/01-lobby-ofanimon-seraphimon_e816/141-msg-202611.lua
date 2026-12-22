-- bML02043.lua
-- Asks, in the lobby talk with the basic parameters staff member (n_digilff), whether to go on: the first choice runs
-- the talk script bML02038, the second shows a last page and closes the talk.
mswk202611 = "TALKFONT02/font00/I<25>"
funcOneMessage(mswk202611)
mswk20262 = "TALKFONT02/font01/I<0>"
mswk20263 = "TALKFONT02/font02/I<1>"
mswk20264 = "TALKFONT02/font00/I<2>"
funcChoiceMessage(mswk20262, mswk20263)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02038.lua")
be:DMcase(1)
funcOneMessage(mswk20264)
funcCloseMessage("talk", "n_digilff", "きほんパラメータ・スタッフ")
be:DMswtEnd()
be:DMrun()
