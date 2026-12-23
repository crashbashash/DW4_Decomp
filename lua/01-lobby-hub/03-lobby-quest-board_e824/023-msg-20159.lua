-- bML01054.lua
-- Part of the talk with the Digi-Elf (n_digilfm): the player accepts or declines a challenge that has to do with a
-- trade. Accepting asks for questf3.lua, which is not among this stage's scripts; declining gets an invitation to
-- come back and ends the talk. Which talk leads here, what the challenge and the trade are, and what questf3.lua was
-- to do is not known.
mswk20159 = "TALKFONT02/font01/I<96>"
mswk20160 = "TALKFONT02/font02/I<97>"
mswk20161 = "TALKFONT02/font00/I<98>"
funcChoiceMessage(mswk20159, mswk20160)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
-- First answer: the player accepts the challenge.
be:DMcase(0)
-- No script of this name is in the stage, and nothing here closes the window after this answer.
be:DMsetLua("questf3.lua")
-- Second answer: he declines, is invited to come back for a trade, and the talk ends.
be:DMcase(1)
funcOneMessage(mswk20161)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
