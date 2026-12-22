-- gene02.lua
-- When enemy group 2 is finished, opens doors 0 and 1, removes their invisible walls and powers up the pad for the
-- Gate Disk. Sets flag 164, so that the group does not come again and door 0 is already open when the stage is next
-- started.
be:sd("MODELCTRL", "g_d4door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON", 30)
g_security = 1
be:FLGset(164, 1)
