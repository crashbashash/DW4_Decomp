-- gene10.lua
-- When enemy group 10 is finished, opens doors 9, 10 and 11 and makes the invisible walls in them passable. Sets flag
-- 196 (group 10 beaten), which keeps door 10 open when the stage is entered again.
be:FLGset(196, 1)
be:sd("MODELCTRL", "g_d4door", 9, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 10, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 11, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT", 45)
