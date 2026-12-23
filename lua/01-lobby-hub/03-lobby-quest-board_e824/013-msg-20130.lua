-- bML01045.lua
-- Choice in the talk with the Digi-Elf (n_digilfm) for somebody already playing the Item Road game (quest 7): quit or
-- go on. Quitting leads to bML01046.lua, which asks once more; going on gets the way to the Item Road through the
-- gate and ends the talk.
mswk20130 = "TALKFONT02/font01/I<69>"
mswk20131 = "TALKFONT02/font02/I<70>"
mswk20132 = "TALKFONT02/font00/I<71>"
funcChoiceMessage(mswk20130, mswk20131)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML01046.lua")
be:DMcase(1)
funcOneMessage(mswk20132)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
