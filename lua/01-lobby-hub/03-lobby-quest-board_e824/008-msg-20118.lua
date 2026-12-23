-- bML01040.lua
-- The Digi-Elf (n_digilfm) offers the game on the Item Road (quest 7). Whoever wants to try goes on to bML01042.lua,
-- which offers the rules; whoever is not interested gets a short goodbye. bML01041.lua is the version for a party
-- that has another quest in progress.
mswk20118 = "TALKFONT02/font01/I<54>"
mswk20119 = "TALKFONT02/font02/I<55>"
mswk20120 = "TALKFONT02/font00/I<56>"
funcChoiceMessage(mswk20118, mswk20119)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML01042.lua")
be:DMcase(1)
funcOneMessage(mswk20120)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
