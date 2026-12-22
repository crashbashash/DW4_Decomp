-- gene09.lua
-- When enemy group 9 is finished, opens door 4 and shortly afterwards makes its invisible wall passable, so that the
-- players can go on.
be:sd("MODELCTRL", "g_d4door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
