-- gene23.lua
-- When enemy group 23 is finished, opens door 10 and removes its invisible wall. Sets flag 154, which keeps the door
-- open on later visits and the group from starting again.
be:sd("MODELCTRL", "g_dtdoor", 10, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
be:FLGset(154, 1)
