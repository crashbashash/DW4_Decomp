-- gene02.lua
-- When enemy group 2 is finished, switches on the security gate (the pad for the Gate Disk) and opens door 1. Sets
-- flag 113, so that the group does not come again and gate and door stay that way on a later visit.
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON", 30)
g_security = 1
be:sd("MODELCTRL", "g_d1door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:FLGset(113, 1)
