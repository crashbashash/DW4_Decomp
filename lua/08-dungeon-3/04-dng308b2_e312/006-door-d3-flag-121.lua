-- gene06.lua
-- Runs when enemy group 6 is finished: opens doors 1 and 2 and removes their invisible walls. Sets flag 121, which
-- keeps the group from coming again and the doors open on later visits.
be:sd("MODELCTRL", "g_d3door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d3door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:FLGset(121, 1)
