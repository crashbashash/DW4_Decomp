-- bML02112.lua
-- Shows the two-page answer to the second line of the three-line menu in bML02111, then continues the lobby talk with
-- bML02100.
mswk204291 = "TALKFONT02/font00/I<251>"
funcOneMessage(mswk204291)
mswk204292 = "TALKFONT02/font00/I<252>"
funcOneMessage(mswk204292)
be:DMsetLua("bML02100.lua")
be:DMrun()
