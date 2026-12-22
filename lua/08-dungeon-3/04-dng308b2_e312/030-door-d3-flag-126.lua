-- gene11.lua
-- Runs when enemy group 11 is finished: opens doors 4 and 5 and removes their invisible walls. Sets flag 126, which
-- keeps the group from coming again and the doors open on later visits.
be:sd("MODELCTRL", "g_d3door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d3door", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:FLGset(126, 1)
