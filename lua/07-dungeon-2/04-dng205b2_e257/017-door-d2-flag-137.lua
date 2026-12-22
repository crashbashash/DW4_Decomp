-- gene05.lua
-- When enemy group 5 is finished, opens doors 3 and 4 and sets flag 137, so that the doors are open on a later visit
-- and the group does not come again.
be:sd("MODELCTRL", "g_d2door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d2door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(137, 1)
