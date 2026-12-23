-- wh1_e_mecha4.lua
-- Runs when the enemy e_mecha4 runs into a wall during its attack SQ_ATCK2: that same copy of the enemy goes on with
-- SQ_ATCK5, another of its attack sequences. The prefix wh1_ tells this attack apart from SQ_ATCK4, for which
-- wh2_e_mecha4.lua is called. What SQ_ATCK5 looks like, and why it follows a wall, is not known.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_ATCK5")
