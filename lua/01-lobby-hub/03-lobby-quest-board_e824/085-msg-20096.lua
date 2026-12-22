-- bML01032.lua
-- Offers the quest Dungeon of Doom in the Digi-Elf's talk: the first answer runs the script that starts it (quest06),
-- the second shows one more line and ends the talk.
mswk20096 = "TALKFONT02/font01/I<37>"
mswk20097 = "TALKFONT02/font02/I<38>"
mswk20098 = "TALKFONT02/font00/I<39>"
funcChoiceMessage(mswk20096, mswk20097)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("quest06.lua")
be:DMcase(1)
funcOneMessage(mswk20098)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
