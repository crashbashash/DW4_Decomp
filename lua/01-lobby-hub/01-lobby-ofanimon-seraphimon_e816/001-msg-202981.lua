-- bML02057.lua
-- Answer to the second topic in the equipment staff member's menu: shows two pages of talk, then goes on to the
-- choice between returning to the topics and ending the talk.
mswk202981 = "TALKFONT02/font00/I<134>"
funcOneMessage(mswk202981)
mswk202982 = "TALKFONT02/font00/I<135>"
funcOneMessage(mswk202982)
be:DMsetLua("bML02060.lua")
be:DMrun()
