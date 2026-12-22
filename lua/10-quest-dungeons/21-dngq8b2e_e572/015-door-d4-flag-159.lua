-- gene16.lua
-- When enemy group 16 is finished, sets flag 159, a flag of this stage, opens door 9 and makes its invisible wall
-- passable.
be:FLGset(159, 1)
be:sd("MODELCTRL", "g_d4door", 9, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT", 45)
