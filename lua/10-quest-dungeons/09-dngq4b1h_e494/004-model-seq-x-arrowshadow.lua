-- bht_x_bltdarrow.lua
-- When an arrow from the stage's traps lands, makes the arrow vanish together with its shadow.
be:MDLsetSeq("SQ_ERAS")
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", "x_arrowshadow", ramNo, "SQ_ERAS")
