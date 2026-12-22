-- gene13.lua
-- When enemy group 13 is finished, opens door 7 and removes its invisible wall. Sets flag 175, which keeps the door
-- open on later visits and the group from starting again.
be:sd("MODELCTRL", "g_d4door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:FLGset(175, 1)
