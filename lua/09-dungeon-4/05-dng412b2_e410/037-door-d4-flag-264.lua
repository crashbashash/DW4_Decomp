-- gene09.lua
-- When enemy group 9 is finished, opens doors 1 and 2 and removes their invisible walls. Sets flag 264, which keeps
-- door 2 open on later visits and the doors from closing for this fight again.
be:sd("MODELCTRL", "g_d4door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:FLGset(264, 1)
