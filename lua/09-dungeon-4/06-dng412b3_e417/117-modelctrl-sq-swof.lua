-- wh2_e_mecha4.lua
-- Called by a sequence of the enemy model e_mecha4: makes that same enemy play its switch-off sequence.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
