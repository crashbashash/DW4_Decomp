-- gene14.lua
-- When enemy group 14 is finished, opens door 20 and removes its invisible wall. Sets flag 188, so that the group
-- does not come again.
be:sd("MODELCTRL", "g_d2door", 20, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall21", 0, "OFFHIT", 45)
be:FLGset(188, 1)
