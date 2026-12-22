-- gene11.lua
-- When enemy group 11 is finished, opens door 7, which was shut for the fight, and removes its invisible wall. Sets
-- flag 110 so that the group does not come again.
be:sd("MODELCTRL", "g_d3door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:FLGset(110, 1)
