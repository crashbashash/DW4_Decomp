-- gene07.lua
-- Runs when enemy group 7 is finished: opens doors 3 and 4 and removes their invisible walls. Sets flag 106, with
-- which door 3 is already open on later visits.
be:sd("MODELCTRL", "g_d4door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(106, 1)
