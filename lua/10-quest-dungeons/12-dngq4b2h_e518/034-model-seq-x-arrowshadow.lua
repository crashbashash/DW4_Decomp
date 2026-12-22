-- bht_x_bltdarrow.lua
-- Makes a trap's arrow vanish when it lands, together with the arrow shadow of the same number.
be:MDLsetSeq("SQ_ERAS")
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", "x_arrowshadow", ramNo, "SQ_ERAS")
