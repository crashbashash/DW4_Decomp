-- bML01034.lua
-- Part of the Digi-Elf's (n_digilfm) talk about the quest Dungeon of Doom: a choice of two answers. The first runs
-- quest06stop.lua, which calls the quest off and clears its flags; with the second the quest goes on, and he sends
-- the player to the open gate to the outside world.
mswk20099 = "TALKFONT02/font01/I<25>"
mswk20100 = "TALKFONT02/font02/I<26>"
mswk20101 = "TALKFONT02/font00/I<40>"
funcChoiceMessage(mswk20099, mswk20100)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("quest06stop.lua")
be:DMcase(1)
funcOneMessage(mswk20101)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
