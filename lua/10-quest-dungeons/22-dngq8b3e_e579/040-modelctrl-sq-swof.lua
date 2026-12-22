-- wh2_e_mecha4.lua
-- Makes the enemy Mecha4 that called it play its switch-off sequence at once. Runs when a sequence of that enemy
-- calls it.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
