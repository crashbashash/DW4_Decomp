-- bML01052.lua
-- Part of the talk with the Digi-Elf (n_digilfm) about quest 8, the Cursed Dungeon: the player gives it up or goes
-- on. Giving up runs quest08stop.lua, which is empty in this stage, so nothing is called off and nothing here closes
-- the window; going on gets a page about the way to the dungeon and ends the talk.
mswk20153 = "TALKFONT02/font01/I<94>"
mswk20154 = "TALKFONT02/font02/I<76>"
mswk20155 = "TALKFONT02/font00/I<95>"
funcChoiceMessage(mswk20153, mswk20154)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
-- By its name it was to call off quest 8; the script is empty here.
be:DMsetLua("quest08stop.lua")
be:DMcase(1)
-- Going on: he is told that the gate to the outside now leads to the Cursed Dungeon.
funcOneMessage(mswk20155)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
