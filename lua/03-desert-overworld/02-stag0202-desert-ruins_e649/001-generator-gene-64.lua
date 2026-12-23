-- gene01.lua
-- When enemy group 1 is finished, starts enemy group 64 as the next wave. Finishing group 64 in turn switches on lift
-- 1 and opens its invisible wall (gene64.lua). Which enemies the two groups have and where they stand is not shown in
-- the scripts.
be:sd("GENERATER", nil, -1, "START", "GENE-64")
