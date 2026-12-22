-- gene11.lua
-- When enemy group 11 is finished, opens door 8 and removes its invisible wall. Sets flag 110, which keeps the group
-- from being started again and the door open on later visits.
be:sd("MODELCTRL", "g_d2door", 8, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT", 45)
be:FLGset(110, 1)
