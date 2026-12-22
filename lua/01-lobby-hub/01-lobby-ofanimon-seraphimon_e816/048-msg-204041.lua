-- bML02102.lua
-- Shows five pages of explanation in the talk with the Ability Chip staff member in the lobby, then runs bML02103,
-- which offers to repeat them.
mswk204041 = "TALKFONT02/font00/I<231>"
funcOneMessage(mswk204041)
mswk204042 = "TALKFONT02/font00/I<150>"
funcOneMessage(mswk204042)
mswk204043 = "TALKFONT02/font00/I<232>"
funcOneMessage(mswk204043)
mswk204044 = "TALKFONT02/font00/I<233>"
funcOneMessage(mswk204044)
mswk204045 = "TALKFONT02/font00/I<234>"
funcOneMessage(mswk204045)
be:DMsetLua("bML02103.lua")
be:DMrun()
