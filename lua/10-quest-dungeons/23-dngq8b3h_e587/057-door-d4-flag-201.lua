-- gene15.lua
-- When enemy group 15 is finished, opens door 15 and shortly after makes its invisible wall passable. Sets flag 201,
-- which keeps the group from being started again and the door open when the stage is loaded again.
be:FLGset(201, 1)
be:sd("MODELCTRL", "g_d4door", 15, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall16", 0, "OFFHIT", 45)
