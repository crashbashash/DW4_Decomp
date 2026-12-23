-- wh2_e_mecha4.lua
-- Runs when the enemy Mecha4 runs into a wall during its attack SQ_ATCK4: that copy of it then plays its sequence
-- SQ_SWOF. The 2 in wh2 tells this wall contact from the one handled by wh1_e_mecha4.lua, which leads to SQ_ATCK5
-- instead. SQ_SWOF usually means switching off; what Mecha4 shows in it is not known.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
