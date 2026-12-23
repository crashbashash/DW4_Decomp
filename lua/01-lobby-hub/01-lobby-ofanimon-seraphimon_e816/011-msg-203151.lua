-- bML02065.lua
-- Answer to the third topic in the menu of the ability and chip equipment staff member (bML02062), powering up
-- ability chips: the data keeper in the lobby's central area raises a chip's parameters with acquired data, at most
-- four times per chip, and not every chip can be raised. Then bML02067 offers to return to the topics or end the
-- talk.
mswk203151 = "TALKFONT02/font00/I<152>"
funcOneMessage(mswk203151)
mswk203152 = "TALKFONT02/font00/I<153>"
funcOneMessage(mswk203152)
mswk203153 = "TALKFONT02/font00/I<154>"
funcOneMessage(mswk203153)
be:DMsetLua("bML02067.lua")
be:DMrun()
