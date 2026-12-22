-- gene10.lua
-- When enemy group 10 is finished, opens doors 7, 8 and 9 and removes their invisible walls. Sets flag 137, so that
-- the group does not come again and the doors are open on later visits.
be:sd("MODELCTRL", "g_d2door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d2door", 8, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d2door", 9, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT", 45)
be:FLGset(137, 1)
