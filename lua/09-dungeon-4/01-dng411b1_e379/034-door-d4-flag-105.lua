-- gene06.lua
-- Runs when enemy group 6 is finished: opens doors 1 and 2 and removes their invisible walls. Sets flag 105, so that
-- the group does not come again and the doors stay open.
be:sd("MODELCTRL", "g_d4door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:FLGset(105, 1)
