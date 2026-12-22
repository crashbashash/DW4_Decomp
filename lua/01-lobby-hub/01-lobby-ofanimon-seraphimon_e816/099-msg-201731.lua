-- bML02004.lua
-- Second topic of the save and load staff member: shows two pages of explanation, then runs the next script of the
-- talk.
mswk201731 = "TALKFONT02/font00/I<9>"
funcOneMessage(mswk201731)
mswk201732 = "TALKFONT02/font00/I<10>"
funcOneMessage(mswk201732)
be:DMsetLua("bML02006.lua")
be:DMrun()
