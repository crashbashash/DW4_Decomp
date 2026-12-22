-- gene05.lua
-- When enemy group 5 is finished, opens doors 3 and 4 and removes their invisible walls. Sets flag 121, which keeps
-- the group from starting again and is read at the stage's start to show door 3 already open.
be:sd("MODELCTRL", "g_d4door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(121, 1)
