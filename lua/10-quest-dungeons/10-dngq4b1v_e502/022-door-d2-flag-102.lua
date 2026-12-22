-- gene03.lua
-- When enemy group 3 is finished, opens door 3 and removes its invisible wall. Sets flag 102, so that the door stays
-- open and the group does not come again.
be:sd("MODELCTRL", "g_d2door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:FLGset(102, 1)
