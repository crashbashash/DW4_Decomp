-- gene04.lua
-- When enemy group 4 is finished, opens doors 2 and 3 and starts enemy group 5. Sets flag 125, which keeps group 4
-- from being started again and both doors open on later visits.
be:sd("MODELCTRL", "g_d3door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d3door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:FLGset(125, 1)
be:sd("GENERATER", nil, -1, "START", "GENE-05")
