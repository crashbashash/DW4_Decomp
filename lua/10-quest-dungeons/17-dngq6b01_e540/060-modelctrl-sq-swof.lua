-- wh2_e_mecha4.lua
-- Makes the enemy model e_mecha4 that called it play its switch-off sequence at once; runs when a sequence of that
-- model calls for it.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
