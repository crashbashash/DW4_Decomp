-- gene17.lua
-- When enemy group 17 is finished, opens door 20 and shortly after makes its invisible wall passable. Sets flag 203,
-- which keeps the group from being started again and the door open when the stage is loaded again.
be:FLGset(203, 1)
be:sd("MODELCTRL", "g_d4door", 20, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall21", 0, "OFFHIT", 45)
