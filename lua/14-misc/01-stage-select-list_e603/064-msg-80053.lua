-- b0001005.lua
-- Second page of the digivolution menu of the Digi-Elf n_digilff number 1, a developers' shortcut, reached from the
-- first page in n_digilff_01. The talking player can unlock one form: Guilmon (sinka02), Dorumon (sinka03) or
-- WereGarurumon (sinka04). The first line opens the next page (b0001006).
mswk80053 = "TALKFONT02/font02/I<13>"
mswk80054 = "TALKFONT02/font03/I<14>"
mswk80055 = "TALKFONT02/font04/I<15>"
-- mswk80029, the line that leads to the next page, is a global and not set in this script.
funcChoiceMessage(mswk80029, mswk80053, mswk80054, mswk80055)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("b0001006.lua")
be:DMcase(1)
be:DMsetLua("sinka02.lua")
be:DMcase(2)
be:DMsetLua("sinka03.lua")
be:DMcase(3)
be:DMsetLua("sinka04.lua")
be:DMswtEnd()
be:DMrun()
