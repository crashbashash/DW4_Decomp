-- bML02110.lua
-- Answer to the fourth topic in the weapon unit staff member's menu (bML02107): five pages on the colors of weapon
-- names, which show how much the values of a weapon are raised. Then bML02097 asks whether to go back into the talk
-- or end it.
mswk204241 = "TALKFONT02/font00/I<244>"
funcOneMessage(mswk204241)
mswk204242 = "TALKFONT02/font00/I<245>"
funcOneMessage(mswk204242)
mswk204243 = "TALKFONT02/font00/I<246>"
funcOneMessage(mswk204243)
mswk204244 = "TALKFONT02/font00/I<247>"
funcOneMessage(mswk204244)
mswk204245 = "TALKFONT02/font00/I<248>"
funcOneMessage(mswk204245)
be:DMsetLua("bML02097.lua")
be:DMrun()
