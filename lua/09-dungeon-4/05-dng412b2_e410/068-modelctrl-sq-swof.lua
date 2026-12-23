-- wh2_e_mecha4.lua
-- Runs when the enemy e_mecha4 runs into a wall during its attack SQ_ATCK4: that same enemy goes on to its switch-off
-- sequence SQ_SWOF, so the wall ends the attack. What the attack and the switch-off sequence look like is not known
-- from the scripts.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
