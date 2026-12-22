-- gene02.lua
-- When enemy group 2 is finished, opens doors 1 and 2 and takes away their invisible walls. Sets flag 212, so that
-- the group does not come again and door 1 is already open on a later visit.
be:sd("MODELCTRL", "g_d3door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d3door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:FLGset(212, 1)
