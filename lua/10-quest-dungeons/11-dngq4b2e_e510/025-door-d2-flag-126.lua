-- gene07.lua
-- When enemy group 7 is finished, opens doors 1, 2 and 5 and removes the invisible walls in them. Sets flag 126, so
-- that the group does not come again and door 1 is no longer shut on the players.
be:sd("MODELCTRL", "g_d2door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d2door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d2door", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:FLGset(126, 1)
