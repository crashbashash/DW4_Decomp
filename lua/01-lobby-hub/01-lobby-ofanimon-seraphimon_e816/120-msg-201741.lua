-- bML02005.lua
-- Three pages of explanation in the talk with the lobby's save and load staff member (n_digilfm); then the scene runs
-- bML02006, which asks whether to go on or end the talk.
mswk201741 = "TALKFONT02/font00/I<11>"
funcOneMessage(mswk201741)
mswk201742 = "TALKFONT02/font00/I<12>"
funcOneMessage(mswk201742)
mswk201743 = "TALKFONT02/font00/I<13>"
funcOneMessage(mswk201743)
be:DMsetLua("bML02006.lua")
be:DMrun()
