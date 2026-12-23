-- gbox04.lua
-- Runs when box group 4, a single box, is finished: starts enemy group 9. Sets flag 112, which start.lua asks for:
-- while it is off, the box group is set up each time the stage is entered, so once it is on this box does not come
-- back.
be:sd("GENERATER", nil, -1, "START", "GENE-09")
be:FLGset(112, 1)
