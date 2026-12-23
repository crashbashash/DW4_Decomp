-- bML01050.lua
-- Continues the talk with the Digi-Elf (n_digilfm) for a player who has not heard of the Cursed Dungeon (second
-- answer in bML01048.lua): explains its curse and asks for help. Accepting runs quest08.lua, which is empty in this
-- stage, so no quest starts and nothing here closes the window; declining gets one more page and ends the talk.

-- Three pages on the curse: it strikes those who attack, and when it is high enough the equipped weapon breaks.
mswk201461 = "TALKFONT02/font00/I<86>"
funcOneMessage(mswk201461)
mswk201462 = "TALKFONT02/font00/I<87>"
funcOneMessage(mswk201462)
mswk201463 = "TALKFONT02/font00/I<88>"
funcOneMessage(mswk201463)
-- The request: its maker has left the dungeon and is to be defeated.
mswk201464 = "TALKFONT02/font00/I<89>"
funcOneMessage(mswk201464)
mswk201465 = "TALKFONT02/font00/I<90>"
funcOneMessage(mswk201465)
-- The same question, answers and refusal as in bML01049.lua.
mswk201466 = "TALKFONT02/font00/I<82>"
funcOneMessage(mswk201466)
mswk20147 = "TALKFONT02/font01/I<83>"
mswk20148 = "TALKFONT02/font02/I<84>"
mswk20149 = "TALKFONT02/font00/I<85>"
funcChoiceMessage(mswk20147, mswk20148)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
-- Accepted: quest08.lua was to start the quest, but it is empty in this stage.
be:DMsetLua("quest08.lua")
be:DMcase(1)
funcOneMessage(mswk20149)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
