-- gene01.lua
-- When enemy group 1 is finished, opens doors 0 and 1 with their invisible walls and powers up the Gate Disk pad.
-- Sets flag 175, so that the group does not come again and door 0 is already open on a later visit.
be:sd("MODELCTRL", "g_d2door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d2door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON", 30)
g_security = 1
be:FLGset(175, 1)
