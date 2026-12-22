-- bML02034.lua
-- Six pages of explanation in the talk with the lobby's level, HP and MP staff member (n_digilfm); then the scene
-- runs bML02036, which asks whether to go on or end the talk.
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
