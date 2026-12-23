-- bML01023.lua
-- Choice in the talk with the Digi-Elf n_digilfm whether to take the quest Captive Dungeon while the party is already
-- on another one. He points this out and asks whether to drop it: the first answer starts Captive Dungeon in its
-- place with quest04.lua, the second gets one more line and ends the talk.
mswk200671 = "TALKFONT02/font00/I<28>"
funcOneMessage(mswk200671)
mswk200672 = "TALKFONT02/font00/I<29>"
funcOneMessage(mswk200672)
mswk20068 = "TALKFONT02/font01/I<30>"
mswk20069 = "TALKFONT02/font02/I<31>"
mswk20070 = "TALKFONT02/font00/I<27>"
funcChoiceMessage(mswk20068, mswk20069)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("quest04.lua")
be:DMcase(1)
funcOneMessage(mswk20070)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
