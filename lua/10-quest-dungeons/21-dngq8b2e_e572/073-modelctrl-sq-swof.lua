-- wh2_e_mecha4.lua
-- Runs when the enemy e_mecha4 runs into a wall during its attack SQ_ATCK4: that same copy of the enemy goes on at
-- once (delay 0) with its sequence SQ_SWOF, a name that usually means switching off. The prefix wh2_ tells this
-- attack apart from SQ_ATCK2, for which wh1_e_mecha4.lua is called. What SQ_SWOF looks like here is not known.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
