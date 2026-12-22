-- gene12.lua
-- When enemy group 12 is finished, opens door 13 and removes its invisible wall. Sets flag 139, so that the group
-- does not come again and the door is open on later visits.
be:sd("MODELCTRL", "g_d2door", 13, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT", 45)
be:FLGset(139, 1)
