-- bML02108.lua
-- Shows the one-page answer to the second line of the four-line menu in bML02107, then continues the lobby talk with
-- bML02097.
mswk204221 = "TALKFONT02/font00/I<242>"
funcOneMessage(mswk204221)
be:DMsetLua("bML02097.lua")
be:DMrun()
