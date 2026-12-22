-- gene04.lua
-- When enemy group 4 is finished, opens door 6 and removes its invisible wall. Sets flag 178, so that the group does
-- not come again.
be:sd("MODELCTRL", "g_d2door", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
be:FLGset(178, 1)
