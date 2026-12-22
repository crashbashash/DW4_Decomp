-- gene00.lua
-- When enemy group 0 is finished, starts enemy groups 22 and 27, the next wave of the fight behind the closed
-- breaking gates.
be:sd("GENERATER", nil, -1, "START", "GENE-22")
be:sd("GENERATER", nil, -1, "START", "GENE-27")
