-- bML01049.lua
-- Continues the talk with the Digi-Elf (n_digilfm) for a player who already knows the Cursed Dungeon (first answer in
-- bML01048.lua): asks him to defeat the Digimon inside. Accepting runs quest08.lua, which is empty in this stage, so
-- no quest starts and nothing here closes the window; declining gets one more page and ends the talk.

-- Three pages: the dungeon is open again, the Digimon inside is to be beaten, will he accept.
mswk201421 = "TALKFONT02/font00/I<80>"
funcOneMessage(mswk201421)
mswk201422 = "TALKFONT02/font00/I<81>"
funcOneMessage(mswk201422)
mswk201423 = "TALKFONT02/font00/I<82>"
funcOneMessage(mswk201423)
mswk20143 = "TALKFONT02/font01/I<83>"
mswk20144 = "TALKFONT02/font02/I<84>"
mswk20145 = "TALKFONT02/font00/I<85>"
funcChoiceMessage(mswk20143, mswk20144)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
-- Accepted: quest08.lua was to start the quest, but it is empty in this stage.
be:DMsetLua("quest08.lua")
be:DMcase(1)
-- Declined: he may come back if he changes his mind.
funcOneMessage(mswk20145)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
