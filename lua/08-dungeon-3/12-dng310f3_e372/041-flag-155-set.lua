-- gene07.lua
-- When enemy group 7 is finished, opens doors 6 and 7 and removes their invisible walls. Sets flag 155, which keeps
-- the group from coming again and the doors open on later visits.
be:sd("MODELCTRL", "g_dtdoor", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_dtdoor", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:FLGset(155, 1)
