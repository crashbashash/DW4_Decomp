-- gene06.lua
-- When enemy group 6 is finished, opens door 4 and makes its invisible wall passable. Sets flag 149, which keeps the
-- group from starting again and the door open on later visits.
be:FLGset(149, 1)
be:sd("MODELCTRL", "g_d4door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
