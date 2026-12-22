-- gene14.lua
-- When enemy group 14 is finished, opens door 8 and makes its invisible wall passable. Sets flag 157, which keeps the
-- group from starting again and the door open on later visits.
be:FLGset(157, 1)
be:sd("MODELCTRL", "g_d4door", 8, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT", 45)
