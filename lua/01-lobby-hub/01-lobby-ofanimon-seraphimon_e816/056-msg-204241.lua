-- bML02110.lua
-- Shows the five-page answer to the fourth line of the four-line menu in bML02107, then continues the lobby talk with
-- bML02097.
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
