-- bML02011.lua
-- Question after an explanation by the lobby's gate staff member (n_digilfm): the first answer returns to the choice
-- of topics in bML02008, the second shows a last page and closes the talk.
mswk201871 = "TALKFONT02/font00/I<25>"
funcOneMessage(mswk201871)
mswk20188 = "TALKFONT02/font01/I<0>"
mswk20189 = "TALKFONT02/font02/I<1>"
mswk20190 = "TALKFONT02/font00/I<2>"
funcChoiceMessage(mswk20188, mswk20189)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02008.lua")
be:DMcase(1)
funcOneMessage(mswk20190)
funcCloseMessage("talk", "n_digilfm", "ゲート・スタッフ")
be:DMswtEnd()
be:DMrun()
