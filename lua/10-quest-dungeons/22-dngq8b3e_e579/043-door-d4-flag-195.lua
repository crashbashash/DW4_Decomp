-- gene09.lua
-- When enemy group 9 is finished, opens doors 5, 6 and 7 and makes the invisible walls in them passable. Sets flag
-- 195 (group 9 beaten), which keeps door 5 open when the stage is entered again.
be:FLGset(195, 1)
be:sd("MODELCTRL", "g_d4door", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
