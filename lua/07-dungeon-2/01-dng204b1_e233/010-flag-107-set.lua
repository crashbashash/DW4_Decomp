-- gene08.lua
-- When enemy group 8 is finished, starts enemy group 9 as the next wave and sets flag 107, so that group 8 is not
-- started again until the flag is cleared at the next start of the stage.
be:sd("GENERATER", nil, -1, "START", "GENE-09", 30)
be:FLGset(107, 1)
