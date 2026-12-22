-- bML02109.lua
-- Shows the two-page answer to the third line of the four-line menu in bML02107, then continues the lobby talk with
-- bML02097.
mswk204231 = "TALKFONT02/font00/I<223>"
funcOneMessage(mswk204231)
mswk204232 = "TALKFONT02/font00/I<243>"
funcOneMessage(mswk204232)
be:DMsetLua("bML02097.lua")
be:DMrun()
