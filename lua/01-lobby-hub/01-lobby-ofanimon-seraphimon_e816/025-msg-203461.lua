-- bML02079.lua
-- One branch of the talk with the Skill System staff member (n_digilfm) in the lobby: shows two pages of text, then
-- goes on to the question whether the player wants to hear more.
mswk203461 = "TALKFONT02/font00/I<187>"
funcOneMessage(mswk203461)
mswk203462 = "TALKFONT02/font00/I<188>"
funcOneMessage(mswk203462)
be:DMsetLua("bML02080.lua")
be:DMrun()
