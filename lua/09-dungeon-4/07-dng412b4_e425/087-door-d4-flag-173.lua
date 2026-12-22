-- gene11.lua
-- When enemy group 11 is finished, opens doors 5 and 6 and removes their invisible walls. Sets flag 173, which keeps
-- the group from starting again and has door 5 open already on later visits.
be:sd("MODELCTRL", "g_d4door", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
be:FLGset(173, 1)
