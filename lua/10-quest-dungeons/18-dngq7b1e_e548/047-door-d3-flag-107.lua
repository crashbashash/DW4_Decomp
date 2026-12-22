-- gene08.lua
-- When enemy group 8 is finished, opens doors 5 and 6 and removes the invisible walls in them. Sets flag 107, which
-- keeps the group from coming again and has door 5 already open when the stage is next entered.
be:FLGset(107, 1)
be:sd("MODELCTRL", "g_d3door", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d3door", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
