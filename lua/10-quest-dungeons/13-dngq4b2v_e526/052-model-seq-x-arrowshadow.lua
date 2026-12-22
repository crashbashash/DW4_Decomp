-- bht_x_bltdarrow.lua
-- Runs when an arrow (x_bltdarrow) lands: makes the arrow vanish together with the arrow shadow of the same number.
be:MDLsetSeq("SQ_ERAS")
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", "x_arrowshadow", ramNo, "SQ_ERAS")
