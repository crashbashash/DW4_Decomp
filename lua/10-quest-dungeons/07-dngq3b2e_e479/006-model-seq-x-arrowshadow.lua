-- bht_x_bltdarrow.lua
-- When an arrow from the arrow trap lands, makes the arrow and its shadow on the floor vanish.
be:MDLsetSeq("SQ_ERAS")
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", "x_arrowshadow", ramNo, "SQ_ERAS")
