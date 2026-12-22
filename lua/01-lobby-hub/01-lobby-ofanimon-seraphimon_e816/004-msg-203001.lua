-- bML02059.lua
-- Answer to the fourth topic in the equipment staff member's menu: shows two pages of talk, then goes on to the
-- choice between returning to the topics and ending the talk.
mswk203001 = "TALKFONT02/font00/I<138>"
funcOneMessage(mswk203001)
mswk203002 = "TALKFONT02/font00/I<139>"
funcOneMessage(mswk203002)
be:DMsetLua("bML02060.lua")
be:DMrun()
