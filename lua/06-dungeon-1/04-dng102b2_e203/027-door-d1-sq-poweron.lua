-- gene03.lua
-- When enemy group 3 is finished, powers on the security gate (the pad for the Gate Disk) and opens door 0 with its
-- invisible wall. Sets flag 117, which keeps the gate powered on later and group 3 from coming again.
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON", 30)
g_security = 1
be:sd("MODELCTRL", "g_d1door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:FLGset(117, 1)
