-- bML02058.lua
-- Answer to the third topic in the equipment staff member's menu: shows two pages of talk, then goes on to the choice
-- between returning to the topics and ending the talk.
mswk202991 = "TALKFONT02/font00/I<136>"
funcOneMessage(mswk202991)
mswk202992 = "TALKFONT02/font00/I<137>"
funcOneMessage(mswk202992)
be:DMsetLua("bML02060.lua")
be:DMrun()
