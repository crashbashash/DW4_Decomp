-- gene01.lua
-- When enemy group 1 is finished, starts group 2 and sets flag 100, so that whoever enters the area again meets group
-- 2 instead of group 1.
be:sd("GENERATER", nil, -1, "START", "GENE-02", 30)
be:FLGset(100, 1)
