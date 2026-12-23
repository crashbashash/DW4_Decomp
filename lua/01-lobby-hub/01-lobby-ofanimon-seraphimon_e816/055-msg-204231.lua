-- bML02109.lua
-- Answer to the third topic in the weapon unit staff member's menu (bML02107), changing weapon units: two pages, the
-- second saying that this is only possible at the Digi-Lab in the main lobby. Then bML02097 asks whether to go back
-- into the talk or end it.
mswk204231 = "TALKFONT02/font00/I<223>"
funcOneMessage(mswk204231)
mswk204232 = "TALKFONT02/font00/I<243>"
funcOneMessage(mswk204232)
be:DMsetLua("bML02097.lua")
be:DMrun()
