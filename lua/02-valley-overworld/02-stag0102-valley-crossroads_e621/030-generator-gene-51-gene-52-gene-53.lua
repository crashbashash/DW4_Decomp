-- gene41.lua
-- Runs when enemy group 41 is finished: starts the next enemies, groups 51, 52 and 53, all at once.
be:sd("GENERATER", nil, -1, "START", "GENE-51")
be:sd("GENERATER", nil, -1, "START", "GENE-52")
be:sd("GENERATER", nil, -1, "START", "GENE-53")
