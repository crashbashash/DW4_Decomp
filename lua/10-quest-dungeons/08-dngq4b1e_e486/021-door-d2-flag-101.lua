-- gene02.lua
-- When enemy group 2 is finished, opens doors 1 and 2 and their invisible walls, then sets flag 101, which keeps the
-- group from being started again and the doors open on a later entry.
be:sd("MODELCTRL", "g_d2door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d2door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:FLGset(101, 1)
