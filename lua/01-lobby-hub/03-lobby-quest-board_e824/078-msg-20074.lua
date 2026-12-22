-- bML01025.lua
-- Offers the quest Trader Hall in the Digi-Elf's talk when no quest is in progress: the first answer runs the script
-- that starts it (quest05), the second shows one more line and ends the talk.
mswk20074 = "TALKFONT02/font01/I<18>"
mswk20075 = "TALKFONT02/font02/I<19>"
mswk20076 = "TALKFONT02/font00/I<20>"
funcChoiceMessage(mswk20074, mswk20075)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("quest05.lua")
be:DMcase(1)
funcOneMessage(mswk20076)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
