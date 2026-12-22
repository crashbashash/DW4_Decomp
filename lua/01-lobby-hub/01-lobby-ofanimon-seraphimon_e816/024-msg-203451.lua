-- bML02078.lua
-- One branch of the talk with the Skill System staff member (n_digilfm) in the lobby: shows five pages of text, then
-- goes on to the question whether the player wants to hear more.
mswk203451 = "TALKFONT02/font00/I<182>"
funcOneMessage(mswk203451)
mswk203452 = "TALKFONT02/font00/I<183>"
funcOneMessage(mswk203452)
mswk203453 = "TALKFONT02/font00/I<184>"
funcOneMessage(mswk203453)
mswk203454 = "TALKFONT02/font00/I<185>"
funcOneMessage(mswk203454)
mswk203455 = "TALKFONT02/font00/I<186>"
funcOneMessage(mswk203455)
be:DMsetLua("bML02080.lua")
be:DMrun()
