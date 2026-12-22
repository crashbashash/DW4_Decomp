-- gene04.lua
-- Runs when enemy group 4 is finished: opens doors 1 and 2, removes their invisible walls and powers up the security
-- gate, the pad for the Gate Disk. Sets flag 103, which keeps the group from starting again and door 1 open on later
-- visits.
be:sd("MODELCTRL", "g_d4door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON", 30)
g_security = 1
be:FLGset(103, 1)
