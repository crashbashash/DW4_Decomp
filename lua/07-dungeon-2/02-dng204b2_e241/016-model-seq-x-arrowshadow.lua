-- bht_x_bltdarrow.lua
-- Runs when an arrow from an arrow shooter lands: makes the arrow and the shadow that belongs to it vanish.
be:MDLsetSeq("SQ_ERAS")
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", "x_arrowshadow", ramNo, "SQ_ERAS")
