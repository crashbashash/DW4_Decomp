-- gene20.lua
-- When enemy group 20 is finished, starts enemy group 91 as the next wave. Which enemies the two groups have, where
-- they stand and whether anything follows the end of group 91 is not known from this stage's scripts.
be:sd("GENERATER", nil, -1, "START", "GENE-91")
