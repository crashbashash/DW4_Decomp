-- gene08.lua
-- When enemy group 8 is finished, opens door 3 and removes its invisible wall. Sets flag 107, which keeps the door
-- open on later visits and the group from starting again.
be:sd("MODELCTRL", "g_dtdoor", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:FLGset(107, 1)
