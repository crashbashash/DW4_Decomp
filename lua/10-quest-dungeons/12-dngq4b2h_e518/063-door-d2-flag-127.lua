-- gene08.lua
-- When enemy group 8 is finished, opens doors 3 and 4 and removes their invisible walls. Sets flag 127, so that the
-- doors do not close and the group does not start again.
be:sd("MODELCTRL", "g_d2door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d2door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(127, 1)
