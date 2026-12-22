-- gene04.lua
-- When enemy group 4 is finished, opens doors 3 and 4 and makes their invisible walls passable. Sets flag 134, so
-- that the group does not come again and door 3 is already open on a later visit.
be:sd("MODELCTRL", "g_dtdoor", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_dtdoor", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(134, 1)
