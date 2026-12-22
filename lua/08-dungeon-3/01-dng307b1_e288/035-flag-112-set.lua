-- gbox04.lua
-- When box group 4 is finished, starts enemy group 9, so that its enemies come, and sets flag 112, a flag of this
-- stage.
be:sd("GENERATER", nil, -1, "START", "GENE-09")
be:FLGset(112, 1)
