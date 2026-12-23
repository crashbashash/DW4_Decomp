-- bML01053.lua
-- Part of the talk with the Digi-Elf (n_digilfm) about quest 8, the Cursed Dungeon: the same choice with the same
-- texts as bML01052.lua, to give the quest up or go on. Giving up runs quest08stop.lua, which is empty in this stage;
-- going on gets one page in reply and ends the talk. Why there are two copies is not known.
mswk20156 = "TALKFONT02/font01/I<94>"
mswk20157 = "TALKFONT02/font02/I<76>"
mswk20158 = "TALKFONT02/font00/I<95>"
funcChoiceMessage(mswk20156, mswk20157)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
-- By its name it was to call off quest 8; the script is empty here, so the window is not closed.
be:DMsetLua("quest08stop.lua")
be:DMcase(1)
funcOneMessage(mswk20158)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
