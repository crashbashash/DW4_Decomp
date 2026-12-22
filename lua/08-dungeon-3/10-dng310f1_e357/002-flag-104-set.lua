-- gene05.lua
-- When enemy group 5 is finished, opens doors 5 and 6 and makes their invisible walls passable. Sets flag 104, which
-- keeps the group from coming again and the doors open on a later visit.
be:sd("MODELCTRL", "g_dtdoor", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_dtdoor", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
be:FLGset(104, 1)
