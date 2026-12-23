-- b0001001.lua
-- First page of the developers' menu that sets the story to a chosen chapter, in the talk with the Digi-Elf
-- (n_digilff) number 0. The first line opens the second page (b0001002); the others run time00 (story back to its
-- beginning), time01 (Death Valley is open) or time02 (Death Valley's boss is beaten).
mswk80008 = "TALKFONT02/font01/I<0>"
mswk80009 = "TALKFONT02/font02/I<1>"
mswk80010 = "TALKFONT02/font03/I<2>"
mswk80011 = "TALKFONT02/font04/I<3>"
funcChoiceMessage(mswk80008, mswk80009, mswk80010, mswk80011)
-- Goes on by the line chosen by the player who is talking; line 0 turns the page.
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("b0001002.lua")
be:DMcase(1)
be:DMsetLua("time00.lua")
be:DMcase(2)
be:DMsetLua("time01.lua")
be:DMcase(3)
be:DMsetLua("time02.lua")
be:DMswtEnd()
be:DMrun()
