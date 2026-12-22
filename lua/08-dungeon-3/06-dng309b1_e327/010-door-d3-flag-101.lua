-- gene02.lua
-- When enemy group 2 is finished, opens door 0 and removes the invisible wall in it. Sets flag 101, which keeps the
-- group from coming again and the door open on later visits.
be:sd("MODELCTRL", "g_d3door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:FLGset(101, 1)
