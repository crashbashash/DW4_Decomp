-- gene06.lua
-- When enemy group 6 is finished, opens doors 6 and 7 and their invisible walls, then sets flag 105, which keeps door
-- 6 from shutting for this fight again and door 7 open on a later entry.
be:sd("MODELCTRL", "g_d2door", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d2door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:FLGset(105, 1)
