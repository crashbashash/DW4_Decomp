-- gene19.lua
-- When enemy group 19 is finished, opens door 12 and removes its invisible wall. Sets flag 181, which keeps the door
-- open on later visits and the group from starting again.
be:sd("MODELCTRL", "g_d4door", 12, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT", 45)
be:FLGset(181, 1)
