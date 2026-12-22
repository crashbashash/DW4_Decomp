-- gene08.lua
-- When enemy group 8 is finished, opens doors 3 and 4 and takes away the invisible walls in them. Sets flag 127,
-- which keeps the group's area script from shutting door 3 again.
be:sd("MODELCTRL", "g_d2door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d2door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(127, 1)
