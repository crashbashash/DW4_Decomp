-- gene18.lua
-- When enemy group 18 is finished, opens doors 12 and 13 and makes their invisible walls passable. Sets flag 161,
-- which keeps the group from starting again and is checked on later visits to show door 12 already open.
be:FLGset(161, 1)
be:sd("MODELCTRL", "g_d4door", 12, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 13, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT", 45)
