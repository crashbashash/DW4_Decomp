-- bML02068.lua
-- Two-way choice in the lobby talk with the battle system staff member (n_digilfm): the first line opens the menu of
-- topics, the second shows a last page and closes the talk.
mswk20321 = "TALKFONT02/font01/I<0>"
mswk20322 = "TALKFONT02/font02/I<1>"
mswk20323 = "TALKFONT02/font00/I<2>"
funcChoiceMessage(mswk20321, mswk20322)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02069.lua")
be:DMcase(1)
funcOneMessage(mswk20323)
funcCloseMessage("talk", "n_digilfm", "バトルシステム・スタッフ")
be:DMswtEnd()
be:DMrun()
