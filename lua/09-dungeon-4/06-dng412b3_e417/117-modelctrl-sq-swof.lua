-- wh2_e_mecha4.lua
-- Runs when the enemy e_mecha4 itself runs into a wall during its attack 4 (SQ_ATCK4, call 'WHit'): makes that same
-- enemy play SQ_SWOF, so the wall decides what follows the attack. SQ_SWOF is by its name a switch-off sequence; what
-- the enemy does in it, and what attack 4 looks like, is not known from the scripts.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
