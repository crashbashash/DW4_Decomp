-- b0001002.lua
-- Second page of the developers' menu that sets the story to a chosen chapter, in the talk with the Digi-Elf
-- (n_digilff) number 0. The first line opens the third page (b0001003); the others run time03 (Dry Land is open),
-- time04 (Venom Jungle is open) or time05 (Machine Pit is open).
mswk80012 = "TALKFONT02/font01/I<0>"
mswk80013 = "TALKFONT02/font02/I<4>"
mswk80014 = "TALKFONT02/font03/I<5>"
mswk80015 = "TALKFONT02/font04/I<6>"
funcChoiceMessage(mswk80012, mswk80013, mswk80014, mswk80015)
-- Goes on by the line chosen by the player who is talking; line 0 turns the page.
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("b0001003.lua")
be:DMcase(1)
be:DMsetLua("time03.lua")
be:DMcase(2)
be:DMsetLua("time04.lua")
be:DMcase(3)
be:DMsetLua("time05.lua")
be:DMswtEnd()
be:DMrun()
