-- gene04.lua
-- When enemy group 04 is finished, starts enemy group 72, whose defeat in turn switches on lift 4.
be:sd("GENERATER", nil, -1, "START", "GENE-72")
