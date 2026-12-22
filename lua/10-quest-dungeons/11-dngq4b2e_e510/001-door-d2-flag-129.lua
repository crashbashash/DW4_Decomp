-- gene10.lua
-- When enemy group 10 is finished, opens door 7 and removes the invisible wall in it. Sets flag 129, which keeps the
-- door open on later visits and the group from starting again.
be:sd("MODELCTRL", "g_d2door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:FLGset(129, 1)
