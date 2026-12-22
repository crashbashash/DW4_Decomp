-- bML01013.lua
-- Offers the talking player two choices in the talk with the quest giver n_digilfm: the first runs the scene script
-- quest01, the second shows one more line and closes the talk. Used while flag 409 (quest act in progress) is off.
mswk20034 = "TALKFONT02/font01/I<3>"
mswk20035 = "TALKFONT02/font02/I<4>"
mswk20036 = "TALKFONT02/font00/I<5>"
funcChoiceMessage(mswk20034, mswk20035)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("quest01.lua")
be:DMcase(1)
funcOneMessage(mswk20036)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
