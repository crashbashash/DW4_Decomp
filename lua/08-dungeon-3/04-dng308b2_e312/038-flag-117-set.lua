-- gene02.lua
-- When enemy group 2 is finished, powers on the security gate, the pad for the Gate Disk, and allows its use. Sets
-- flag 117, which keeps the group from coming again and the gate powered on later visits.
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON", 30)
g_security = 1
be:FLGset(117, 1)
