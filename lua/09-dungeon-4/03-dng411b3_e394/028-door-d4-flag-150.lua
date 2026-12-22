-- gene17.lua
-- When enemy group 17 is finished, opens doors 11 and 12 and removes their invisible walls. Sets flag 150, so that
-- the group does not come again and door 11 is already open when the stage is next loaded.
be:sd("MODELCTRL", "g_d4door", 11, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 12, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT", 45)
be:FLGset(150, 1)
