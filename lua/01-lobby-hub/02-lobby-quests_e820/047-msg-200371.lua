-- bML01014.lua
-- Choice in the talk with the Digi-Elf n_digilfm whether to take the quest Barbarian Cave while the party is already
-- on another one (flag 409 on, 376 off). He points out the other job and asks whether to cancel it: the first answer
-- starts Barbarian Cave with quest01.lua in its place, the second gets one more line and ends the talk.

-- Two pages: he notices that the party has another job and asks whether to cancel it.
mswk200371 = "TALKFONT02/font00/I<6>"
funcOneMessage(mswk200371)
mswk200372 = "TALKFONT02/font00/I<7>"
funcOneMessage(mswk200372)
-- The two answers, yes and no, and his line after a no.
mswk20038 = "TALKFONT02/font01/I<8>"
mswk20039 = "TALKFONT02/font02/I<9>"
mswk20040 = "TALKFONT02/font00/I<5>"
funcChoiceMessage(mswk20038, mswk20039)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
-- Yes: quest01.lua starts Barbarian Cave.
be:DMcase(0)
be:DMsetLua("quest01.lua")
-- No: one more line, and the talk ends; the other quest goes on.
be:DMcase(1)
funcOneMessage(mswk20040)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
