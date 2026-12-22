-- n_digilfm_02.lua
-- Talk with the Digi-Elf (n_digilfm) number 2: one message, then three choices. The first ends the talk; the other
-- two run the scripts hard and veryhard.
funcOpenMessage("talk", "n_digilfm", "デジルフ")
mswk80096 = "TALKFONT02/font00/I<77>"
funcOneMessage(mswk80096)
mswk80097 = "TALKFONT02/font01/I<78>"
mswk80098 = "TALKFONT02/font02/I<79>"
mswk80099 = "TALKFONT02/font03/I<80>"
funcChoiceMessage(mswk80097, mswk80098, mswk80099)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMcase(1)
be:DMsetLua("hard.lua")
be:DMcase(2)
be:DMsetLua("veryhard.lua")
be:DMswtEnd()
be:DMrun()
