-- gene09.lua
-- When enemy group 9 is finished, opens door 7 and removes its invisible wall. Sets flag 108, which keeps the group
-- from being started again and the door open on later visits.
be:sd("MODELCTRL", "g_d2door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:FLGset(108, 1)
