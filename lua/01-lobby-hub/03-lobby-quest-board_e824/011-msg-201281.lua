-- bML01043.lua
-- The Digi-Elf (n_digilfm) explains the rules of the Item Road (quest 7): what is collected may be kept and the boss
-- brings a reward, but picking up a bad item ends the game and costs all money. After that no real script follows, so
-- the quest is not started and the talk window is not closed here.
mswk201281 = "TALKFONT02/font00/I<64>"
funcOneMessage(mswk201281)
mswk201282 = "TALKFONT02/font00/I<65>"
funcOneMessage(mswk201282)
mswk201283 = "TALKFONT02/font00/I<66>"
funcOneMessage(mswk201283)
mswk201284 = "TALKFONT02/font00/I<67>"
funcOneMessage(mswk201284)
-- The name is only a blank. Why is not known; bML01044.lua asks for quest07.lua at this point.
be:DMsetLua(" ")
be:DMrun()
