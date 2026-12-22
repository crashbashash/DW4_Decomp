-- gene02.lua
-- When enemy group 2 is finished, powers up the security gate, the pad for the Gate Disk. Sets flag 257, which keeps
-- the gate powered on later visits and the group from starting again.
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON", 30)
g_security = 1
be:FLGset(257, 1)
