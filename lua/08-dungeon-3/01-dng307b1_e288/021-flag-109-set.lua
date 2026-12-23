-- gbox01.lua
-- Runs when box group 1, a single box, is finished: starts enemy group 3 and sets flag 109, which keeps this box from
-- being set up again once enemy group 3 is finished too.
be:sd("GENERATER", nil, -1, "START", "GENE-03")
be:FLGset(109, 1)
