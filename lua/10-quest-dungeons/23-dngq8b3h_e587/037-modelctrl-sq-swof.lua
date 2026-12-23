-- wh2_e_mecha4.lua
-- Runs when the enemy e_mecha4 runs into a wall during its attack SQ_ATCK4, and makes that copy break off the attack
-- and play SQ_SWOF, by its name a switch-off sequence. For the attack SQ_ATCK2 there is wh1_e_mecha4.lua, which leads
-- to SQ_ATCK5. What SQ_ATCK4 and SQ_SWOF show on this enemy is not known.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
