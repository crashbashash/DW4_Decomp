-- gene08.lua
-- When enemy group 8 is finished, opens door 13 and removes the invisible wall in it. Sets flag 107, which keeps the
-- area of that group from shutting door 12 again.
be:sd("MODELCTRL", "g_d2door", 13, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT", 45)
be:FLGset(107, 1)
