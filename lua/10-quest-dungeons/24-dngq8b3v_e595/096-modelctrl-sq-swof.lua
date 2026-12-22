-- wh2_e_mecha4.lua
-- Makes the e_mecha4 enemy that called it play its switch-off sequence. Runs when a sequence of that enemy calls it.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
