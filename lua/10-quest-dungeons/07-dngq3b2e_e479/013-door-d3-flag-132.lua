-- gene11.lua
-- When enemy group 11 is finished, opens door 8 and removes its invisible wall. Sets flag 132, which keeps the group
-- from being started again and the door open on later visits.
be:sd("MODELCTRL", "g_d3door", 8, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT", 45)
be:FLGset(132, 1)
