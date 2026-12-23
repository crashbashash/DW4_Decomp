-- wh1_e_mecha4.lua
-- Called by the sequence SQ_ATCK2 of the enemy e_mecha4 when the enemy itself runs into a wall during that attack: it
-- goes over to its attack sequence SQ_ATCK5. The sister script wh2_ handles a wall met in SQ_ATCK4. The numbers are
-- only the model's own order of attacks; what SQ_ATCK2 and SQ_ATCK5 look like is not known from the scripts.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_ATCK5")
