-- gene06.lua
-- When enemy group 6 is finished, opens doors 4, 5 and 6 and takes their invisible walls away. Sets flag 105, so that
-- the group does not come again and door 4 is already open when the stage is next entered.
be:FLGset(105, 1)
be:sd("MODELCTRL", "g_d4door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
