-- wh1_e_mecha4.lua
-- Runs when the enemy e_mecha4 runs into a wall during its attack SQ_ATCK2, and makes that copy go on at once with
-- its attack sequence SQ_ATCK5. After a wall hit in SQ_ATCK4, wh2_e_mecha4.lua plays SQ_SWOF instead. What the two
-- attacks look like, and why a wall leads to SQ_ATCK5, is not known.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_ATCK5")
