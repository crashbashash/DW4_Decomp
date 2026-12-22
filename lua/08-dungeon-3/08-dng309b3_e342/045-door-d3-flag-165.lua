-- gene09.lua
-- When enemy group 9 is finished, opens doors 1 and 2 with their invisible walls and powers on the security gate, so
-- that its pad works. Sets flag 165, which keeps the group from coming again.
be:sd("MODELCTRL", "g_d3door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d3door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON", 30)
g_security = 1
be:FLGset(165, 1)
