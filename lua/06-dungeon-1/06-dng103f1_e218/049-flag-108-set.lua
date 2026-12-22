-- gene09.lua
-- When enemy group 9 is finished, starts group 10 half a second later as the next wave and sets flag 108 (group 9
-- finished). The start script clears that flag again if group 10 was not beaten.
be:sd("GENERATER", nil, -1, "START", "GENE-10", 30)
be:FLGset(108, 1)
