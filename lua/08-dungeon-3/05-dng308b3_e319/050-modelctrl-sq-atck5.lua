-- wh1_e_mecha4.lua
-- Runs when a Mecha4, one of the three bosses of this stage, runs into a wall during its attack SQ_ATCK2: the same
-- Mecha4 goes straight on with SQ_ATCK5. What the two attacks look like, and why a wall leads to another attack, is
-- not known. For a wall met during SQ_ATCK4 there is wh2_e_mecha4.lua.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_ATCK5")
