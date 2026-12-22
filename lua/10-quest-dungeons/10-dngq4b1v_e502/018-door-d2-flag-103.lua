-- gene04.lua
-- When enemy group 4 is finished, opens door 4 and removes its invisible wall. Sets flag 103, so that the door stays
-- open and the group does not come again.
be:sd("MODELCTRL", "g_d2door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(103, 1)
