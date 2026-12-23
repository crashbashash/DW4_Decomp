-- gene99.lua
-- When enemy group 99 is finished, that is, all its enemies are beaten, starts enemy group 172 as the next wave.
-- Groups 19, 40 and 63 of this stage are followed by 169, 170 and 171 in the same way. Which enemies the groups hold
-- is in the stage's generator files.
be:sd("GENERATER", nil, -1, "START", "GENE-172")
