-- bML02112.lua
-- Answer to the second topic in the armor board staff member's menu (bML02111), changing equipment: an empty slot can
-- be filled at once, a board already set is changed in the Status Screen or at the Digi-Lab. Then bML02100 asks
-- whether to go back into the talk or end it.
mswk204291 = "TALKFONT02/font00/I<251>"
funcOneMessage(mswk204291)
mswk204292 = "TALKFONT02/font00/I<252>"
funcOneMessage(mswk204292)
be:DMsetLua("bML02100.lua")
be:DMrun()
