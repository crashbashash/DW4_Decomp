-- bML02077.lua
-- Answer to the second topic in the skill system staff member's menu (bML02075): what the six combat skills do,
-- namely more damage and fewer missed hits with the weapons. Then bML02080 asks whether to return to the explanations
-- or end the talk.
mswk203441 = "TALKFONT02/font00/I<180>"
funcOneMessage(mswk203441)
mswk203442 = "TALKFONT02/font00/I<181>"
funcOneMessage(mswk203442)
be:DMsetLua("bML02080.lua")
be:DMrun()
