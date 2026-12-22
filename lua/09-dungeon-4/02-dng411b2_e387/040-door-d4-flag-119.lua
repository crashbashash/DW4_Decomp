-- gene03.lua
-- When enemy group 3 is finished, opens door 1 and removes its invisible wall. Sets flag 119, which keeps the group
-- from starting again and the door open on later visits.
be:sd("MODELCTRL", "g_d4door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:FLGset(119, 1)
