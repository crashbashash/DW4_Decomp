-- bML02065.lua
-- Answer to the third topic in the menu of the ability and chip equipment staff member: shows three pages of talk,
-- then goes on to the choice between returning to the topics and ending the talk.
mswk203151 = "TALKFONT02/font00/I<152>"
funcOneMessage(mswk203151)
mswk203152 = "TALKFONT02/font00/I<153>"
funcOneMessage(mswk203152)
mswk203153 = "TALKFONT02/font00/I<154>"
funcOneMessage(mswk203153)
be:DMsetLua("bML02067.lua")
be:DMrun()
