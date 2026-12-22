-- gene16.lua
-- When enemy group 16 is finished, opens doors 6 and 7 and removes their invisible walls. Sets flag 147, which keeps
-- the doors open on later visits and the group from starting again.
be:sd("MODELCTRL", "g_dtdoor", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_dtdoor", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:FLGset(147, 1)
