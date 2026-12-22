-- gene15.lua
-- When enemy group 15 is finished, opens door 6 and removes the invisible wall in it. Sets flag 153, which keeps the
-- group from coming again and the door open on later visits.
be:sd("MODELCTRL", "g_d3door", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
be:FLGset(153, 1)
