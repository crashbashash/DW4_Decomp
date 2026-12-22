-- bML02113.lua
-- Shows the seven-page answer to the third line of the three-line menu in bML02111, then continues the lobby talk
-- with bML02100.
mswk204301 = "TALKFONT02/font00/I<253>"
funcOneMessage(mswk204301)
mswk204302 = "TALKFONT02/font00/I<254>"
funcOneMessage(mswk204302)
mswk204303 = "TALKFONT02/font00/I<255>"
funcOneMessage(mswk204303)
mswk204304 = "TALKFONT02/font00/I<256>"
funcOneMessage(mswk204304)
mswk204305 = "TALKFONT02/font00/I<257>"
funcOneMessage(mswk204305)
mswk204306 = "TALKFONT02/font00/I<247>"
funcOneMessage(mswk204306)
mswk204307 = "TALKFONT02/font00/I<248>"
funcOneMessage(mswk204307)
be:DMsetLua("bML02100.lua")
be:DMrun()
