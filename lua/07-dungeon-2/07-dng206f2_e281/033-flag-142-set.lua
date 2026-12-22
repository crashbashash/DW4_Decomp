-- gene11.lua
-- When enemy group 11 is finished, opens door 5 and removes its invisible wall. Sets flag 142, which keeps the door
-- open on later visits and the group from starting again.
be:sd("MODELCTRL", "g_dtdoor", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:FLGset(142, 1)
