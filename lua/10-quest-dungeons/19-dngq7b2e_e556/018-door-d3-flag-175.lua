-- gene10.lua
-- When enemy group 10 is finished, opens doors 9 and 10 and takes away their invisible walls. Sets flag 175, which
-- keeps the group from being started again.
be:FLGset(175, 1)
be:sd("MODELCTRL", "g_d3door", 9, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d3door", 10, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
