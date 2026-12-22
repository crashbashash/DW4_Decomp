-- gene01.lua
-- When enemy group 1 is finished, opens door 0 and takes away its invisible wall. Sets flag 166, which keeps the door
-- open and the group from being started again.
be:FLGset(166, 1)
be:sd("MODELCTRL", "g_d3door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
