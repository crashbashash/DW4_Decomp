-- gene07.lua
-- When enemy group 7 is finished, opens doors 7 and 8 and makes their invisible walls passable. Sets flag 106, which
-- keeps the group from coming again and the doors open on a later visit.
be:sd("MODELCTRL", "g_dtdoor", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_dtdoor", 8, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT", 45)
be:FLGset(106, 1)
