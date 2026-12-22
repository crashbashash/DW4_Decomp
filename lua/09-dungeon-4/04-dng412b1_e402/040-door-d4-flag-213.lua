-- gene03.lua
-- When enemy group 3 is finished, opens door 4 and makes its invisible wall passable. Sets flag 213, so that the
-- group does not come again and the door is already open on a later visit.
be:sd("MODELCTRL", "g_d4door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(213, 1)
