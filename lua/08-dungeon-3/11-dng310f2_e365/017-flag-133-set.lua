-- gene03.lua
-- When enemy group 3 is finished, opens door 2, makes its invisible wall passable and powers up the security gate,
-- the pad for the Gate Disk. Sets flag 133, which keeps the group from coming again and door 2 open.
be:sd("MODELCTRL", "g_dtdoor", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON", 30)
g_security = 1
be:FLGset(133, 1)
