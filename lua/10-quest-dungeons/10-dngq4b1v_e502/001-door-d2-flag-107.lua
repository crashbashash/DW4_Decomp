-- gene08.lua
-- When enemy group 8 is finished, opens door 13 and removes its invisible wall. Sets flag 107, which keeps the door
-- open when the stage is loaded again.
be:sd("MODELCTRL", "g_d2door", 13, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT", 45)
be:FLGset(107, 1)
