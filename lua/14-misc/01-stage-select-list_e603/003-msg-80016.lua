-- b0001003.lua
-- Third and last page of the developers' menu that sets the story, in the talk with the Digi-Elf (n_digilff) number
-- 0. The first line changes nothing and ends the talk; the others run time06 (story finished, final boss defeated) or
-- fieldquest (sets the flags of the valley river event and the shop counter if a player is level 16 or higher).
mswk80016 = "TALKFONT02/font01/I<7>"
mswk80017 = "TALKFONT02/font02/I<8>"
mswk80027 = "TALKFONT02/font03/I<9>"
funcChoiceMessage(mswk80016, mswk80017, mswk80027)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMcase(1)
be:DMsetLua("time06.lua")
be:DMcase(2)
be:DMsetLua("fieldquest.lua")
be:DMswtEnd()
be:DMrun()
