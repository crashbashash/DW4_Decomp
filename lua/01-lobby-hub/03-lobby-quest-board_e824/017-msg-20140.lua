-- bML01048.lua
-- Part of the talk with the Digi-Elf (n_digilfm) that leads to the offer of quest 8, the Cursed Dungeon: the player
-- says whether he has heard of it. If yes, bML01049.lua goes straight to the request; if no, bML01050.lua explains
-- the dungeon's curse first.
mswk20140 = "TALKFONT02/font01/I<78>"
mswk20141 = "TALKFONT02/font02/I<79>"
funcChoiceMessage(mswk20140, mswk20141)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML01049.lua")
be:DMcase(1)
be:DMsetLua("bML01050.lua")
be:DMswtEnd()
be:DMrun()
