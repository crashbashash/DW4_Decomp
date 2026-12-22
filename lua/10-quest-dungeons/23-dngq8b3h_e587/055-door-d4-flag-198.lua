-- gene12.lua
-- When enemy group 12 is finished, opens door 12 and shortly after makes its invisible wall passable. Sets flag 198,
-- which keeps the group from being started again and the door open when the stage is loaded again.
be:FLGset(198, 1)
be:sd("MODELCTRL", "g_d4door", 12, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT", 45)
