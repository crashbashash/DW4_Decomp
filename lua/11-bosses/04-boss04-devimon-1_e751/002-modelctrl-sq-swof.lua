-- wh2_e_mecha4bs.lua
-- Called by a sequence of an e_mecha4bs enemy in the Devimon fight: makes that same enemy play its switch-off
-- sequence.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
