-- gene07.lua
-- When enemy group 7 is finished, opens doors 0 and 1 and switches on the security gate, the pad for the Gate Disk.
-- Sets flag 133, which keeps all this so on later visits and the group from coming again.
be:sd("MODELCTRL", "g_d3door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d3door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON", 30)
g_security = 1
be:FLGset(133, 1)
