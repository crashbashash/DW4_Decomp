-- gene02.lua
-- When enemy group 2 is finished, opens door 0 and removes the invisible wall in it. Sets flag 121, which keeps the
-- door open on later visits and the group from starting again.
be:sd("MODELCTRL", "g_d2door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:FLGset(121, 1)
