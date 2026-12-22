-- gene10.lua
-- When enemy group 10 is finished, opens door 3 and removes its invisible wall. Sets flag 172, which keeps the door
-- open on later visits and the group from starting again.
be:sd("MODELCTRL", "g_d4door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:FLGset(172, 1)
