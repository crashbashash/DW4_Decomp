-- bML02066.lua
-- Answer to the fourth topic in the menu of the ability and chip equipment staff member: shows three pages of talk,
-- then goes on to the choice between returning to the topics and ending the talk.
mswk203161 = "TALKFONT02/font00/I<155>"
funcOneMessage(mswk203161)
mswk203162 = "TALKFONT02/font00/I<156>"
funcOneMessage(mswk203162)
mswk203163 = "TALKFONT02/font00/I<157>"
funcOneMessage(mswk203163)
be:DMsetLua("bML02067.lua")
be:DMrun()
