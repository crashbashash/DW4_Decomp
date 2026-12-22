-- gene10.lua
-- When enemy group 10 is finished, opens door 3 and removes the invisible wall in it. Sets flag 109, which keeps the
-- group from coming again and the door open on later visits.
be:sd("MODELCTRL", "g_d3door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:FLGset(109, 1)
