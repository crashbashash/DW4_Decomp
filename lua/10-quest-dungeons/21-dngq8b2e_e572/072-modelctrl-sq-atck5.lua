-- wh1_e_mecha4.lua
-- Called from a sequence of the enemy e_mecha4: makes that same enemy go on with its attack sequence 5 (SQ_ATCK5).
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_ATCK5")
