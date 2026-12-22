-- gene02.lua
-- When enemy group 2 is finished, opens doors 0 and 1 and sets flag 101, so that the group does not come again and
-- the doors are open on a later visit.
be:sd("MODELCTRL", "g_d2door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d2door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:FLGset(101, 1)
