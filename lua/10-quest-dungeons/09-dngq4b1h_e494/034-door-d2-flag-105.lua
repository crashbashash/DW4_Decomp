-- gene06.lua
-- When enemy group 6 is finished, opens doors 6 and 7 and removes the invisible walls in them. Sets flag 105, which
-- keeps the area of that group from shutting door 6 again.
be:sd("MODELCTRL", "g_d2door", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d2door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:FLGset(105, 1)
