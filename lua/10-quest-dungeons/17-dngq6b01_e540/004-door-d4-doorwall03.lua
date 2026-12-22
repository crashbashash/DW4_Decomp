-- gene06.lua
-- When enemy group 6 is finished, opens door 2 and shortly afterwards makes its invisible wall passable, so that the
-- players can go on.
be:sd("MODELCTRL", "g_d4door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
