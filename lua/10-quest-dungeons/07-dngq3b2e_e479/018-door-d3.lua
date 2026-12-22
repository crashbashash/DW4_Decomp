-- gene14.lua
-- When enemy group 14, the trap for a wrong offering on the highest difficulty, is finished, opens door 10 again.
-- Clears flag 143, so that another wrong offering can set off the trap once more.
be:sd("MODELCTRL", "g_d3door", 10, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
be:FLGset(143, 0)
