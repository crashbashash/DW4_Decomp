-- gene03.lua
-- When enemy group 3 is finished, opens doors 4 and 5 and removes the invisible walls in them. Sets flag 102, which
-- keeps the group from coming again and has door 4 already open on a later visit.
be:sd("MODELCTRL", "g_dtdoor", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_dtdoor", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:FLGset(102, 1)
