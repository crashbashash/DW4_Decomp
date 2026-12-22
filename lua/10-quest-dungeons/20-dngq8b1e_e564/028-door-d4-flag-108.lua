-- gene09.lua
-- When enemy group 9 is finished, opens door 9 and takes away its invisible wall. Sets flag 108, which keeps the door
-- from closing and the group from starting again.
be:FLGset(108, 1)
be:sd("MODELCTRL", "g_d4door", 9, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT", 45)
