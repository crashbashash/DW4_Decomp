-- bht_x_bltdarrow.lua
-- When a trap arrow lands, makes it vanish together with the arrow shadow of the same number.
be:MDLsetSeq("SQ_ERAS")
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", "x_arrowshadow", ramNo, "SQ_ERAS")
