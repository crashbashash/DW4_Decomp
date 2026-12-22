-- gene13.lua
-- When enemy group 13 is finished, opens doors 5 and 6 and removes their invisible walls. Sets flag 268, so that the
-- doors do not close for this fight again.
be:sd("MODELCTRL", "g_d4door", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
be:FLGset(268, 1)
