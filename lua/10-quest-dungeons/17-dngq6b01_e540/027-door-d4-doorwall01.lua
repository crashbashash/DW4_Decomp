-- gene03.lua
-- When enemy group 3 is finished, opens door 0 and shortly afterwards makes its invisible wall passable, so that the
-- players can go on.
be:sd("MODELCTRL", "g_d4door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
