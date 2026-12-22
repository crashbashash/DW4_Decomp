-- gene01.lua
-- When enemy group 1 is finished, opens door 0, takes away its invisible wall and powers up the security gate, the
-- pad for the Gate Disk. Sets flag 211, so that the group does not come again and the door is already open on a later
-- visit.
be:sd("MODELCTRL", "g_d3door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON", 30)
g_security = 1
be:FLGset(211, 1)
