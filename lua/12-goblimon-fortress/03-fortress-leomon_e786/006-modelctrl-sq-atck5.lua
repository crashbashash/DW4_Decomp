-- wh1_e_mecha4.lua
-- Called by a sequence of the enemy Mecha4: makes that same Mecha4 play its attack sequence 5.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_ATCK5")
