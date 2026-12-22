-- gene13.lua
-- When enemy group 13 is finished, powers on the security gate, the pad for the Gate Disk, and sets flag 146, which
-- keeps the group from being started again and the gate powered on later visits.
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON", 30)
g_security = 1
be:FLGset(146, 1)
