-- gene10.lua
-- When enemy group 10 is finished, opens door 15 and removes its invisible wall. Sets flag 184, so that the group
-- does not come again.
be:sd("MODELCTRL", "g_d2door", 15, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall16", 0, "OFFHIT", 45)
be:FLGset(184, 1)
