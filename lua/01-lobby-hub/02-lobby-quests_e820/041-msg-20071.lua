-- bML01024.lua
-- Choice in the talk with the Digi-Elf n_digilfm whether to stop the quest Captive Dungeon while it is under way: the
-- first answer calls it off with quest04stop.lua, the second keeps it, and he says that the gate now leads to the
-- Captive Dungeon before the talk ends.
mswk20071 = "TALKFONT02/font01/I<32>"
mswk20072 = "TALKFONT02/font02/I<11>"
mswk20073 = "TALKFONT02/font00/I<33>"
funcChoiceMessage(mswk20071, mswk20072)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("quest04stop.lua")
be:DMcase(1)
funcOneMessage(mswk20073)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
