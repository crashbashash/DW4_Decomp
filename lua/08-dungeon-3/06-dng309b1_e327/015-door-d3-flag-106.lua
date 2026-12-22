-- gene07.lua
-- When enemy group 7 is finished, opens door 1 and removes the invisible wall in it. Sets flag 106, which keeps the
-- group from coming again and the door open on later visits.
be:sd("MODELCTRL", "g_d3door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:FLGset(106, 1)
