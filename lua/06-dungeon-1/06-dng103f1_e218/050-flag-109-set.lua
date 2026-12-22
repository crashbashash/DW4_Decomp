-- gene10.lua
-- When enemy group 10 is finished, opens doors 4, 5 and 6 and removes their invisible walls. Sets flag 109, which
-- keeps the doors open on later visits and the group from starting again.
be:sd("MODELCTRL", "g_dtdoor", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_dtdoor", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_dtdoor", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
be:FLGset(109, 1)
