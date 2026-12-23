-- gene08.lua
-- Runs when enemy group 8 is finished and starts enemy group 53, so that a second wave follows the first. Which
-- enemies the two groups hold is not known here.
be:sd("GENERATER", nil, -1, "START", "GENE-53")
