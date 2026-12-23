-- wh2_e_mecha4bs.lua
-- Called when an e_mecha4bs, one of the up to three enemies that fight beside Devimon, runs into a wall during its
-- attack SQ_ATCK4: makes that same enemy play SQ_SWOF, its switch-off sequence. After SQ_ATCK2 a wall leads to a
-- further attack instead (wh1_e_mecha4bs.lua). What the player sees of SQ_SWOF, and why this attack ends so, is not
-- known.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
