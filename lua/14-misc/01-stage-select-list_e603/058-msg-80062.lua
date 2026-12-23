-- b0001008.lua
-- Fourth of the five pages after the first in the digivolution menu of the Digi-Elf n_digilff number 1, a developers'
-- shortcut. The talking player can unlock one form: Imperialdramon FM (sinka11), Imperialdramon PM (sinka12) or
-- MetalGarurumon (sinka13). The first line opens the last page (b0001009).
mswk80062 = "TALKFONT02/font02/I<22>"
mswk80063 = "TALKFONT02/font03/I<23>"
mswk80064 = "TALKFONT02/font04/I<24>"
-- mswk80029, the line that leads to the next page, is a global and not set in this script.
funcChoiceMessage(mswk80029, mswk80062, mswk80063, mswk80064)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("b0001009.lua")
be:DMcase(1)
be:DMsetLua("sinka11.lua")
be:DMcase(2)
be:DMsetLua("sinka12.lua")
be:DMcase(3)
be:DMsetLua("sinka13.lua")
be:DMswtEnd()
be:DMrun()
