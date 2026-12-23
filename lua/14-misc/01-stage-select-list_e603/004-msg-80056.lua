-- b0001006.lua
-- A page of the developers' digivolution menu in the talk with the Digi-Elf (n_digilff) number 1, reached from
-- b0001005. The first line opens the next page (b0001007); the others unlock one form for the player who is talking:
-- HerculesKabuterimon (sinka05), WarGreymon (sinka06) or ClavisAngemon (sinka07).
mswk80056 = "TALKFONT02/font02/I<16>"
mswk80057 = "TALKFONT02/font03/I<17>"
mswk80058 = "TALKFONT02/font04/I<18>"
-- mswk80029, the line for the next page, was set by n_digilff_01 at the start of the talk; it is a global and still
-- holds.
funcChoiceMessage(mswk80029, mswk80056, mswk80057, mswk80058)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("b0001007.lua")
be:DMcase(1)
be:DMsetLua("sinka05.lua")
be:DMcase(2)
be:DMsetLua("sinka06.lua")
be:DMcase(3)
be:DMsetLua("sinka07.lua")
be:DMswtEnd()
be:DMrun()
