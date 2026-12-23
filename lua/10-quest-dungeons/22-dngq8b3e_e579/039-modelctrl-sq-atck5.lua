-- wh1_e_mecha4.lua
-- Runs when the enemy e_mecha4 runs into a wall during its second attack (SQ_ATCK2): it goes over to its fifth
-- attack, SQ_ATCK5. What that attack looks like is not known. The sister script wh2_ answers a wall during the fourth
-- attack, but with SQ_SWOF.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_ATCK5")
