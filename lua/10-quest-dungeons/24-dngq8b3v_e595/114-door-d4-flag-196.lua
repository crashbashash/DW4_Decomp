-- gene10.lua
-- When enemy group 10 is finished, opens doors 9, 10 and 11 and removes the invisible walls in them. It also sets
-- flag 196, which marks the group as beaten and lets the stage's start script show the doors already open.
be:FLGset(196, 1)
be:sd("MODELCTRL", "g_d4door", 9, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 10, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 11, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT", 45)
