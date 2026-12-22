-- bML02035.lua
-- Two pages of explanation in the talk with the lobby's level, HP and MP staff member (n_digilfm); then the scene
-- runs bML02036, which asks whether to go on or end the talk.
mswk202441 = "TALKFONT02/font00/I<82>"
funcOneMessage(mswk202441)
mswk202442 = "TALKFONT02/font00/I<83>"
funcOneMessage(mswk202442)
be:DMsetLua("bML02036.lua")
be:DMrun()
