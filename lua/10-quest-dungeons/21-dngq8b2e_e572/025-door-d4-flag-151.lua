-- gene08.lua
-- When enemy group 8 is finished, opens doors 5 and 6 and makes their invisible walls passable. Sets flag 151, which
-- keeps the group from starting again and is checked on later visits to show door 5 already open.
be:FLGset(151, 1)
be:sd("MODELCTRL", "g_d4door", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
