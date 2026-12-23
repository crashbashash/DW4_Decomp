-- wh2_e_mecha4.lua
-- Runs when the enemy e_mecha4 runs into a wall during its fourth attack (SQ_ATCK4): it plays the sequence SQ_SWOF
-- (switch off). What that sequence shows is not known. The sister script wh1_ answers a wall during the second
-- attack, but with SQ_ATCK5.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
