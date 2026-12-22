-- bML02097.lua
-- Follows an explanation by the weapon unit staff member (n_digilfm) in the lobby: shows a page and offers two
-- choices. The first leads back into the talk, the second shows a last page and closes it.
mswk203891 = "TALKFONT02/font00/I<225>"
funcOneMessage(mswk203891)
mswk20390 = "TALKFONT02/font01/I<0>"
mswk20391 = "TALKFONT02/font02/I<205>"
mswk20392 = "TALKFONT02/font00/I<218>"
funcChoiceMessage(mswk20390, mswk20391)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02107.lua")
be:DMcase(1)
funcOneMessage(mswk20392)
funcCloseMessage("talk", "n_digilfm", "ウェポン・ユニット・スタッフ")
be:DMswtEnd()
be:DMrun()
