-- bML02071.lua
-- Answer to the second topic in the battle system staff member's menu: shows two pages of talk, then goes on to the
-- choice between returning to the topics and ending the talk.
mswk203291 = "TALKFONT02/font00/I<162>"
funcOneMessage(mswk203291)
mswk203292 = "TALKFONT02/font00/I<163>"
funcOneMessage(mswk203292)
be:DMsetLua("bML02073.lua")
be:DMrun()
