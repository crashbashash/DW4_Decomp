-- wh1_e_mecha4.lua
-- Runs when the enemy e_mecha4 itself runs into a wall during its attack 2 (SQ_ATCK2, call 'WHit'): makes that same
-- enemy go on to its attack 5. What attack 5 looks like is not known from the scripts.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_ATCK5")
