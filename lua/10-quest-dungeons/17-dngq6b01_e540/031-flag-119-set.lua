-- gene14.lua
-- When enemy group 14 is finished, starts enemy group 15 as the next wave and sets flag 119 (group 15 has been
-- started).
be:sd("GENERATER", nil, -1, "START", "GENE-15")
be:FLGset(119, 1)
