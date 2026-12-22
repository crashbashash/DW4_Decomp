-- gene15.lua
-- When enemy group 15 is finished, opens door 10 and makes its invisible wall passable. Sets flag 158, which keeps
-- the group from starting again and the door open on later visits.
be:FLGset(158, 1)
be:sd("MODELCTRL", "g_d4door", 10, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
