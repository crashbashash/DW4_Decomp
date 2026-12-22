-- gene14.lua
-- When enemy group 14 is finished, opens door 10 and makes its invisible wall passable. Sets flag 224, which an area
-- script checks when all players stand in its area.
be:sd("MODELCTRL", "g_d4door", 10, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
be:FLGset(224, 1)
