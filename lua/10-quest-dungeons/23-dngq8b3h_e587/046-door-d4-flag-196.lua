-- gene10.lua
-- Runs when enemy group 10 is finished: opens doors 9, 10 and 11 and makes their invisible walls passable. Sets flag
-- 196, by which the stage's start finds doors 10 and 11 open already.
be:FLGset(196, 1)
be:sd("MODELCTRL", "g_d4door", 9, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 10, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 11, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT", 45)
