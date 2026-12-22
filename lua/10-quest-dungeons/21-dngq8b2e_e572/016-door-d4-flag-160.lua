-- gene17.lua
-- When enemy group 17 is finished, opens door 11 and makes its invisible wall passable. Sets flag 160, which keeps
-- the group from starting again and the door open on later visits.
be:FLGset(160, 1)
be:sd("MODELCTRL", "g_d4door", 11, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT", 45)
