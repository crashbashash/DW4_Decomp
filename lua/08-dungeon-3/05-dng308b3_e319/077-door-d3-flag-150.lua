-- gene12.lua
-- When enemy group 12 is finished, opens doors 4 and 5 and removes the invisible walls in them. Sets flag 150, which
-- keeps the group from coming again and is checked at the stage's start to show door 4 already open.
be:sd("MODELCTRL", "g_d3door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d3door", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:FLGset(150, 1)
