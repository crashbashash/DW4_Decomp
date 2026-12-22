-- gene01.lua
-- When enemy group 1 is finished, opens door 0 and removes its invisible wall. Sets flag 100, so that the door stays
-- open and the group does not come again.
be:sd("MODELCTRL", "g_d2door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:FLGset(100, 1)
