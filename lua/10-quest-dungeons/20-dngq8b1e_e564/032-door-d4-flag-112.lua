-- gene13.lua
-- When enemy group 13 is finished, opens door 11 and takes away its invisible wall. Sets flag 112, which keeps the
-- door from closing and the group from starting again.
be:FLGset(112, 1)
be:sd("MODELCTRL", "g_d4door", 11, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT", 45)
