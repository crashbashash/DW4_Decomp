-- gene03.lua
-- When enemy group 3 is finished, sets flag 146, opens door 1 and takes away the invisible wall in it, so that the
-- players can pass.
be:FLGset(146, 1)
be:sd("MODELCTRL", "g_d4door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
