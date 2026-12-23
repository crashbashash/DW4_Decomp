-- b0001004.lua
-- Developers' shortcut: second page of the level menu in the talk with the Digi-Elf n_digilfm number 0, reached from
-- its first page. The first line opens the last page (b0001010); the other three run lv76, lv106 and lv999, which set
-- the experience of every player in the game to the amount for level 76, 106 or 999.
mswk80035 = "TALKFONT02/font02/I<10>"
mswk80048 = "TALKFONT02/font03/I<11>"
mswk80036 = "TALKFONT02/font04/I<12>"
-- mswk80049, the first line (next page), is not set here: it is a global that must be left from a script run earlier.
-- Why these three levels were chosen is not known.
funcChoiceMessage(mswk80049, mswk80035, mswk80048, mswk80036)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("b0001010.lua")
be:DMcase(1)
be:DMsetLua("lv76.lua")
be:DMcase(2)
be:DMsetLua("lv106.lua")
be:DMcase(3)
be:DMsetLua("lv999.lua")
be:DMswtEnd()
be:DMrun()
