-- gene04.lua
-- When enemy group 4 is finished, opens door 1 and shortly afterwards makes its invisible wall passable, so that the
-- players can go on.
be:sd("MODELCTRL", "g_d4door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
