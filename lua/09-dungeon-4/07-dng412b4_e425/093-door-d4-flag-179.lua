-- gene17.lua
-- When enemy group 17 is finished, opens door 11 and removes its invisible wall. Sets flag 179, which keeps the door
-- open on later visits and the group from starting again.
be:sd("MODELCTRL", "g_d4door", 11, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT", 45)
be:FLGset(179, 1)
