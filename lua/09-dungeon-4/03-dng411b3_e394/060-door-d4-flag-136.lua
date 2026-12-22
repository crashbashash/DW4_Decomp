-- gene03.lua
-- When enemy group 3 is finished, opens doors 1 and 2 and sets flag 136, so that the group is not started again and
-- door 1 is already open on later visits.
be:sd("MODELCTRL", "g_d4door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:FLGset(136, 1)
