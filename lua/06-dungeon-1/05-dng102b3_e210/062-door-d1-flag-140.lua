-- gene02.lua
-- When enemy group 2 is finished, opens doors 0 and 1, lets players pass their invisible walls and powers up the Gate
-- Disk pad. Sets flag 140, which keeps the group from coming again and door 0 open from the stage's start.
be:sd("MODELCTRL", "g_d1door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d1door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON", 30)
g_security = 1
be:FLGset(140, 1)
