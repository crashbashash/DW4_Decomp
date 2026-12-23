-- bML02033.lua
-- Explanation of EXP Levels by the lobby's level, HP and MP staff member (n_digilfm), one of the four topics of
-- bML02031: four pages on what the level means, gaining EXP from enemies, and where to see how much is missing for
-- the next level. Then bML02036 asks whether to go back to the topics or end the talk.
mswk202421 = "TALKFONT02/font00/I<72>"
funcOneMessage(mswk202421)
mswk202422 = "TALKFONT02/font00/I<73>"
funcOneMessage(mswk202422)
mswk202423 = "TALKFONT02/font00/I<74>"
funcOneMessage(mswk202423)
mswk202424 = "TALKFONT02/font00/I<75>"
funcOneMessage(mswk202424)
be:DMsetLua("bML02036.lua")
be:DMrun()
