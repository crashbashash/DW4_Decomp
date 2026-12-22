-- gene26.lua
-- When enemy group 26 is finished, opens door 10 and takes away its invisible wall. Sets flag 182, so that the group
-- does not come again and the door is already open on a later visit.
be:sd("MODELCTRL", "g_d3door", 10, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
be:FLGset(182, 1)
