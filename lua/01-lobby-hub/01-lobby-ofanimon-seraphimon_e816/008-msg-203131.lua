-- bML02063.lua
-- Answer to the first topic in the menu of the ability and chip equipment staff member: shows six pages of talk, then
-- goes on to the choice between returning to the topics and ending the talk.
mswk203131 = "TALKFONT02/font00/I<144>"
funcOneMessage(mswk203131)
mswk203132 = "TALKFONT02/font00/I<145>"
funcOneMessage(mswk203132)
mswk203133 = "TALKFONT02/font00/I<146>"
funcOneMessage(mswk203133)
mswk203134 = "TALKFONT02/font00/I<147>"
funcOneMessage(mswk203134)
mswk203135 = "TALKFONT02/font00/I<148>"
funcOneMessage(mswk203135)
mswk203136 = "TALKFONT02/font00/I<149>"
funcOneMessage(mswk203136)
be:DMsetLua("bML02067.lua")
be:DMrun()
