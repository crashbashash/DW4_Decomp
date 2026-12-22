-- bML02003.lua
-- First topic of the save and load staff member: shows two pages of explanation, then runs the next script of the
-- talk.
mswk201721 = "TALKFONT02/font00/I<7>"
funcOneMessage(mswk201721)
mswk201722 = "TALKFONT02/font00/I<8>"
funcOneMessage(mswk201722)
be:DMsetLua("bML02006.lua")
be:DMrun()
