-- bML02064.lua
-- Answer to the second topic in the menu of the ability and chip equipment staff member: shows two pages of talk,
-- then goes on to the choice between returning to the topics and ending the talk.
mswk203141 = "TALKFONT02/font00/I<150>"
funcOneMessage(mswk203141)
mswk203142 = "TALKFONT02/font00/I<151>"
funcOneMessage(mswk203142)
be:DMsetLua("bML02067.lua")
be:DMrun()
