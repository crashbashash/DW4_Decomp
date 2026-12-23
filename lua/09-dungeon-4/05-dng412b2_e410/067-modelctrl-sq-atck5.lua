-- wh1_e_mecha4.lua
-- Runs when the enemy e_mecha4 runs into a wall during its attack SQ_ATCK2: that same enemy goes on to its attack
-- SQ_ATCK5. So the wall ends the one attack and begins the other. What the two attacks look like is not known from
-- the scripts.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_ATCK5")
