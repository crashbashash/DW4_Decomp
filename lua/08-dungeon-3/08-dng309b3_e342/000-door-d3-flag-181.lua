-- gene25.lua
-- When enemy group 25 is finished, opens door 7 and takes away its invisible wall. Sets flag 181, so that the group
-- does not come again and the door is already open on a later visit.
be:sd("MODELCTRL", "g_d3door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:FLGset(181, 1)
