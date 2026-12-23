-- gene25.lua
-- Runs when enemy group 25 is finished and starts enemy group 54, so that a second wave follows the first. Which
-- enemies the two groups hold is not known here.
be:sd("GENERATER", nil, -1, "START", "GENE-54")
