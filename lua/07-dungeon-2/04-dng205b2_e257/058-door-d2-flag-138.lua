-- gene06.lua
-- When enemy group 6 is finished, opens doors 7 and 8 and removes the invisible walls in them. Sets flag 138, so that
-- the group does not come again and door 7 is already open when the stage is next entered.
be:sd("MODELCTRL", "g_d2door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d2door", 8, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT", 45)
be:FLGset(138, 1)
