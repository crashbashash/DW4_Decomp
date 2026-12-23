-- wh1_e_mecha4bs.lua
-- Called when an e_mecha4bs, one of the up to three enemies that fight beside Devimon, runs into a wall during its
-- attack SQ_ATCK2: makes that same enemy go on with SQ_ATCK5. The script chooses what follows the collision; what
-- SQ_ATCK5 looks like is not known.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_ATCK5", 0)
