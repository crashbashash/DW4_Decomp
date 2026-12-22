-- gene12.lua
-- When enemy group 12 is finished, opens door 7 and removes its invisible wall. Sets flag 133, after which the area
-- that shuts this door leaves it open.
be:sd("MODELCTRL", "g_d3door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:FLGset(133, 1)
