-- gbox09.lua
-- When box group 9 is finished, enemy group 9 comes and flag 159 is set. While that flag is on and flag 141 is off,
-- an area of the stage can start the group as well.
be:sd("GENERATER", nil, -1, "START", "GENE-09")
be:FLGset(159, 1)
