-- bML02077.lua
-- Answer to the second topic in the skill system staff member's menu: shows two pages of talk, then hands over to the
-- next script of the conversation.
mswk203441 = "TALKFONT02/font00/I<180>"
funcOneMessage(mswk203441)
mswk203442 = "TALKFONT02/font00/I<181>"
funcOneMessage(mswk203442)
be:DMsetLua("bML02080.lua")
be:DMrun()
