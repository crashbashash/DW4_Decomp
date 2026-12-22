-- gene19.lua
-- When enemy group 19 is finished, opens doors 8, 9 and 10 and makes the invisible walls in them passable. Sets flag
-- 118, by which the stage's setup has doors 8 and 10 open from the start.
be:sd("MODELCTRL", "g_d4door", 8, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 9, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 10, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
be:FLGset(118, 1)
