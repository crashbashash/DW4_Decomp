-- gene05.lua
-- When enemy group 5 is finished, opens door 3 and takes away its invisible wall. Sets flag 170, which the script of
-- area 5 checks.
be:FLGset(170, 1)
be:sd("MODELCTRL", "g_d3door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
