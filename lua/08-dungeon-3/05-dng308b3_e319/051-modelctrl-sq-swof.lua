-- wh2_e_mecha4.lua
-- Called by a sequence of the Mecha4 enemy: makes that same Mecha4 play its switch-off sequence.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
