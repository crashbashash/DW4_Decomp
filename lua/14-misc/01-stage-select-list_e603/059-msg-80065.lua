-- b0001009.lua
-- Last page of the digivolution menu of the Digi-Elf n_digilff number 1, a developers' shortcut, reached from
-- b0001008. The talking player can unlock one form: Dukemon CM (Crimson Mode, sinka14) or Susanoomon (sinka15). The
-- third line learns nothing and ends the talk.
mswk80065 = "TALKFONT02/font01/I<25>"
mswk80066 = "TALKFONT02/font02/I<26>"
mswk80083 = "TALKFONT02/font03/I<27>"
funcChoiceMessage(mswk80065, mswk80066, mswk80083)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("sinka14.lua")
be:DMcase(1)
be:DMsetLua("sinka15.lua")
be:DMcase(2)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMswtEnd()
be:DMrun()
