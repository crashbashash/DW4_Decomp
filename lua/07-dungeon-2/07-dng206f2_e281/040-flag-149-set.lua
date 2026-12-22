-- gene18.lua
-- When enemy group 18 is finished, opens door 8 and removes its invisible wall. Sets flag 149, which keeps the door
-- open on later visits and the group from starting again.
be:sd("MODELCTRL", "g_dtdoor", 8, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT", 45)
be:FLGset(149, 1)
