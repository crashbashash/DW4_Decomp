-- bht_x_bltdarrow.lua
-- When an arrow from a trap lands, makes the arrow vanish together with the shadow that has the same number.
be:MDLsetSeq("SQ_ERAS")
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", "x_arrowshadow", ramNo, "SQ_ERAS")
