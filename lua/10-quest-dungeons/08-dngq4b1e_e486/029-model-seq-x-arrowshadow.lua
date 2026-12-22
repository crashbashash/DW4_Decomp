-- bht_x_bltdarrow.lua
-- When an arrow (x_bltdarrow) lands, makes it vanish together with the arrow shadow that carries the same number.
be:MDLsetSeq("SQ_ERAS")
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", "x_arrowshadow", ramNo, "SQ_ERAS")
