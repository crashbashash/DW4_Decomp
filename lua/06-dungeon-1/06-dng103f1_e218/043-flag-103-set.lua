-- gene04.lua
-- When enemy group 4 is finished, opens door 0 and removes its invisible wall. Sets flag 103, which keeps the door
-- open on later visits and the group from starting again.
be:sd("MODELCTRL", "g_dtdoor", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:FLGset(103, 1)
