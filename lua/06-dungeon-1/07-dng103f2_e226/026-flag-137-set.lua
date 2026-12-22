-- gene15.lua
-- When enemy group 15 is finished, starts group 16 half a second later and sets flag 137, so that group 15 is not
-- started again. The stage's start clears this flag as long as flag 138 (group 16 finished) is off.
be:sd("GENERATER", nil, -1, "START", "GENE-16", 30)
be:FLGset(137, 1)
