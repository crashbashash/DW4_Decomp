-- bML02058.lua
-- Answer to the third topic in the equipment staff member's menu (bML02055), the Sub Slot: it holds only one armor
-- board of the kind marked for it, and such boards have no Mods, so they take no ability chips. Then bML02060 offers
-- to return to the topics or end the talk.
mswk202991 = "TALKFONT02/font00/I<136>"
funcOneMessage(mswk202991)
mswk202992 = "TALKFONT02/font00/I<137>"
funcOneMessage(mswk202992)
be:DMsetLua("bML02060.lua")
be:DMrun()
