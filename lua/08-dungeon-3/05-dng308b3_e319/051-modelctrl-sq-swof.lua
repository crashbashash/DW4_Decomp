-- wh2_e_mecha4.lua
-- Runs when a Mecha4, one of the three bosses of this stage, runs into a wall during its attack SQ_ATCK4: the same
-- Mecha4 goes on with SQ_SWOF, by its name a switching off. What the attack and SQ_SWOF look like, and why a wall
-- leads to it, is not known. For a wall met during SQ_ATCK2 there is wh1_e_mecha4.lua.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
-- The last 0 is the delay in frames: at once, the same as leaving it out.
be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
