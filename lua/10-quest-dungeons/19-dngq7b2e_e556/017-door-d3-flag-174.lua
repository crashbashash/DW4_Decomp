-- gene09.lua
-- When enemy group 9 is finished, opens doors 7 and 8 and takes away their invisible walls. Sets flag 174, which
-- keeps the group from being started again.
be:FLGset(174, 1)
be:sd("MODELCTRL", "g_d3door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d3door", 8, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT", 45)
