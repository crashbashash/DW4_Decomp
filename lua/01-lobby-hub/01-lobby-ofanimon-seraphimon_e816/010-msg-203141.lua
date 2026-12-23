-- bML02064.lua
-- Answer to the second topic in the menu of the ability and chip equipment staff member (bML02062), where ability
-- chips can be equipped: there are chips for weapon units, for armor boards and for both, and one item cannot hold
-- two of the same chip that raise the same parameter. Then bML02067 offers to return to the topics or end the talk.
mswk203141 = "TALKFONT02/font00/I<150>"
funcOneMessage(mswk203141)
mswk203142 = "TALKFONT02/font00/I<151>"
funcOneMessage(mswk203142)
be:DMsetLua("bML02067.lua")
be:DMrun()
