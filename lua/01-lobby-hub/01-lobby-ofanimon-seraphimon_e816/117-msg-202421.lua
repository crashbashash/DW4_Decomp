-- bML02033.lua
-- Four pages of explanation in the talk with the lobby's level, HP and MP staff member (n_digilfm); then the scene
-- runs bML02036, which asks whether to go on or end the talk.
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
