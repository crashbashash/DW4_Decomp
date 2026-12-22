-- gene16.lua
-- When enemy group 16 is finished, opens door 9 and removes its invisible wall. Sets flag 178, so that the area which
-- shuts this door does not shut it again.
be:sd("MODELCTRL", "g_d4door", 9, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT", 45)
be:FLGset(178, 1)
