-- bML02076.lua
-- Answer to the first topic in the skill system staff member's menu: shows eight pages of talk, then hands over to
-- the next script of the conversation.
mswk203431 = "TALKFONT02/font00/I<172>"
funcOneMessage(mswk203431)
mswk203432 = "TALKFONT02/font00/I<173>"
funcOneMessage(mswk203432)
mswk203433 = "TALKFONT02/font00/I<174>"
funcOneMessage(mswk203433)
mswk203434 = "TALKFONT02/font00/I<175>"
funcOneMessage(mswk203434)
mswk203435 = "TALKFONT02/font00/I<176>"
funcOneMessage(mswk203435)
mswk203436 = "TALKFONT02/font00/I<177>"
funcOneMessage(mswk203436)
mswk203437 = "TALKFONT02/font00/I<178>"
funcOneMessage(mswk203437)
mswk203438 = "TALKFONT02/font00/I<179>"
funcOneMessage(mswk203438)
be:DMsetLua("bML02080.lua")
be:DMrun()
