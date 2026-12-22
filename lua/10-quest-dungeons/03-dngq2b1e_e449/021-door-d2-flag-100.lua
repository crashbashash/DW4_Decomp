-- gene01.lua
-- When enemy group 1 is finished, opens doors 0 and 1 together with their invisible walls, sets flag 100 and starts
-- enemy group 2.
be:sd("MODELCTRL", "g_d2door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d2door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:FLGset(100, 1)
be:sd("GENERATER", nil, -1, "START", "GENE-02")
