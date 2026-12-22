-- gene02.lua
-- When enemy group 2 is finished, opens door 1 and takes away its invisible wall. Sets flag 167, which keeps the door
-- open and the group from being started again.
be:FLGset(167, 1)
be:sd("MODELCTRL", "g_d3door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
