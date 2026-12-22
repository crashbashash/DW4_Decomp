-- bML02032.lua
-- First topic of the staff member for level, HP and MP: shows three pages of explanation, then runs the next script
-- of the talk.
mswk202411 = "TALKFONT02/font00/I<69>"
funcOneMessage(mswk202411)
mswk202412 = "TALKFONT02/font00/I<70>"
funcOneMessage(mswk202412)
mswk202413 = "TALKFONT02/font00/I<71>"
funcOneMessage(mswk202413)
be:DMsetLua("bML02036.lua")
be:DMrun()
