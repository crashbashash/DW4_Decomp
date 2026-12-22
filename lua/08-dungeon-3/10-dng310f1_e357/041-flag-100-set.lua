-- gene01.lua
-- When enemy group 1 is finished, opens doors 0 and 1 and removes the invisible walls in them. Sets flag 100, which
-- keeps the group from coming again and has door 0 already open when the stage is next loaded.
be:sd("MODELCTRL", "g_dtdoor", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_dtdoor", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:FLGset(100, 1)
