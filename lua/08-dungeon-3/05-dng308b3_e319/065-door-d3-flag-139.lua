-- gene01.lua
-- When enemy group 1 is finished, opens doors 0 and 1 and removes the invisible walls in them. Sets flag 139, which
-- keeps the group from coming again and is checked at the stage's start to show door 0 already open.
be:sd("MODELCTRL", "g_d3door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d3door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:FLGset(139, 1)
