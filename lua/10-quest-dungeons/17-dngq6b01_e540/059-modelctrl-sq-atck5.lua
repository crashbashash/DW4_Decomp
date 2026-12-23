-- wh1_e_mecha4.lua
-- Runs when the enemy Mecha4 runs into a wall during its attack SQ_ATCK2: it then goes over to its attack SQ_ATCK5.
-- The 1 in wh1 tells this wall contact from that of its other attack, SQ_ATCK4, which has the script
-- wh2_e_mecha4.lua. What SQ_ATCK5 looks like is not known.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_ATCK5")
