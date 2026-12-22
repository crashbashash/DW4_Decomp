-- wh1_e_mecha4.lua
-- Called by a sequence of the enemy e_mecha4: makes that same copy of the enemy play its attack sequence 5.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_ATCK5")
