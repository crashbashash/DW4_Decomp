-- wh1_e_mecha4.lua
-- Runs when the enemy e_mecha4 hits a wall during its attack 2 (SQ_ATCK2): the same copy of the enemy then goes over
-- to its attack 5 (SQ_ATCK5). What attack 5 looks like is not known from the scripts.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_ATCK5")
