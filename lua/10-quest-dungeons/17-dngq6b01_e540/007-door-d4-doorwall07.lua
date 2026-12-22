-- gene10.lua
-- When enemy group 10 is finished, opens door 6 and shortly afterwards makes its invisible wall passable, so that the
-- players can go on.
be:sd("MODELCTRL", "g_d4door", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
