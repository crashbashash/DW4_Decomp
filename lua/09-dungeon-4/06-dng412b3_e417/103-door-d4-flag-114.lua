-- gene15.lua
-- Runs when enemy group 15 is finished: opens doors 6 and 7 and removes their invisible walls. Sets flag 114, which
-- keeps the group from starting again and door 6 open on later visits.
be:sd("MODELCTRL", "g_d4door", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:FLGset(114, 1)
