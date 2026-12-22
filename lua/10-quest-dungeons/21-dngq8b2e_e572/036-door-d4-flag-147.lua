-- gene04.lua
-- When enemy group 4 is finished, sets flag 147, which keeps the group from coming again, and opens doors 2 and 3
-- together with their invisible walls.
be:FLGset(147, 1)
be:sd("MODELCTRL", "g_d4door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
