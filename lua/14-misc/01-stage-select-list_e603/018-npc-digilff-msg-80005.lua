-- n_digilff_00.lua
-- Talk with the Digi-Elf (n_digilff) number 0: one message, then two choices. The first opens a menu of several pages
-- (b0001001) that leads to the time scripts and fieldquest; the second ends the talk.
funcOpenMessage("talk", "n_digilff", "デジルフ")
mswk80005 = "TALKFONT02/font00/I<48>"
funcOneMessage(mswk80005)
mswk80006 = "TALKFONT02/font01/I<49>"
mswk80007 = "TALKFONT02/font02/I<50>"
funcChoiceMessage(mswk80006, mswk80007)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("b0001001.lua")
be:DMcase(1)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMswtEnd()
be:DMrun()
