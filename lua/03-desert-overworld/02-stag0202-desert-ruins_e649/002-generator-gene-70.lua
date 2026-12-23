-- gene03.lua
-- When enemy group 3 is finished, starts enemy group 70 as the next wave. Finishing group 70 in turn switches on lift
-- 3 and opens its invisible wall (gene70.lua). Which enemies the two groups have and where they stand is not shown in
-- the scripts.
be:sd("GENERATER", nil, -1, "START", "GENE-70")
