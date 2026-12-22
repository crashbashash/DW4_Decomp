-- gene13.lua
-- When enemy group 13 is finished, opens door 11 and makes its invisible wall passable. Sets flag 223, so that the
-- group does not come again and the door is already open on a later visit.
be:sd("MODELCTRL", "g_d4door", 11, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT", 45)
be:FLGset(223, 1)
