-- bML02027.lua
-- First topic of the icon staff member: shows two pages of explanation, then goes on to the question that leads back
-- to the topics or ends the talk.
mswk202271 = "TALKFONT02/font00/I<61>"
funcOneMessage(mswk202271)
mswk202272 = "TALKFONT02/font00/I<62>"
funcOneMessage(mswk202272)
be:DMsetLua("bML02029.lua")
be:DMrun()
