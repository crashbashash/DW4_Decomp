-- wh2_e_mecha4.lua
-- Runs when the enemy e_mecha4 hits a wall during its attack 4 (SQ_ATCK4): the same copy of the enemy then plays
-- SQ_SWOF, its switch-off sequence, instead of going on with the attack. What attack 4 and the switching off look
-- like, and why a wall causes it, is not known from the scripts.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
