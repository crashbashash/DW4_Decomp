-- gene10.lua
-- When enemy group 10 is finished, opens door 7 and makes its invisible wall passable. Sets flag 129, which keeps the
-- group from coming again and the door open on later visits.
be:sd("MODELCTRL", "g_d2door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:FLGset(129, 1)
