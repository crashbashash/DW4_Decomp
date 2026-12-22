-- gene13.lua
-- When enemy group 13 is finished, opens door 9 and removes its invisible wall. Sets flag 134, so that the area there
-- neither brings the group nor shuts the door again.
be:sd("MODELCTRL", "g_d3door", 9, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT", 45)
be:FLGset(134, 1)
