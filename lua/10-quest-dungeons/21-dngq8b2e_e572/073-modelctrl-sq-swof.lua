-- wh2_e_mecha4.lua
-- Called from a sequence of the enemy e_mecha4: makes that same enemy play its switch-off sequence (SQ_SWOF).
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
