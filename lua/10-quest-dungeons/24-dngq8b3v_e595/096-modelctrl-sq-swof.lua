-- wh2_e_mecha4.lua
-- Called by the sequence SQ_ATCK4 of the enemy e_mecha4 when the enemy itself runs into a wall during that attack: it
-- goes over to the sequence SQ_SWOF, by its name 'switch off'. The sister script wh1_ handles a wall met in SQ_ATCK2
-- and leads to another attack instead. What SQ_ATCK4 and SQ_SWOF look like on this enemy is not known from the
-- scripts.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
