-- wh2_e_mecha4.lua
-- Runs when the boss Mecha4 runs into a wall during its attack SQ_ATCK4: that same Mecha4 plays its switch-off
-- sequence SQ_SWOF. The prefix wh2 marks the second of its two wall scripts; after SQ_ATCK2, wh1_e_mecha4.lua leads
-- to another attack instead. What SQ_SWOF looks like on it is not known from the scripts.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
