-- gene03.lua
-- When enemy group 3 is finished, switches on the pad for the Gate Disk and opens door 0. Sets flag 125, so that the
-- group does not come again and pad and door stay on and open.
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON", 30)
g_security = 1
be:sd("MODELCTRL", "g_dtdoor", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:FLGset(125, 1)
