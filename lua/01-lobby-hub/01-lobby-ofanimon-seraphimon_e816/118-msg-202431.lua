-- bML02034.lua
-- Explanation of HP by the lobby's level, HP and MP staff member (n_digilfm), one of the four topics of bML02031: six
-- pages on defeat at 0 HP, the backup chip left behind, the loss of EXP and BITS, and being revived. Then bML02036
-- asks whether to go back to the topics or end the talk.
mswk202431 = "TALKFONT02/font00/I<76>"
funcOneMessage(mswk202431)
mswk202432 = "TALKFONT02/font00/I<77>"
funcOneMessage(mswk202432)
mswk202433 = "TALKFONT02/font00/I<78>"
funcOneMessage(mswk202433)
mswk202434 = "TALKFONT02/font00/I<79>"
funcOneMessage(mswk202434)
mswk202435 = "TALKFONT02/font00/I<80>"
funcOneMessage(mswk202435)
mswk202436 = "TALKFONT02/font00/I<81>"
funcOneMessage(mswk202436)
be:DMsetLua("bML02036.lua")
be:DMrun()
