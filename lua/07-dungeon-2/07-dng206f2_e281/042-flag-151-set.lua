-- gene20.lua
-- When enemy group 20 is finished, opens door 9 and removes its invisible wall. Sets flag 151, which keeps the door
-- open on later visits and the group from starting again.
be:sd("MODELCTRL", "g_dtdoor", 9, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT", 45)
be:FLGset(151, 1)
