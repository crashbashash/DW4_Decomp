-- gene02.lua
-- When enemy group 2 is finished, opens door 1 and removes its invisible wall. Sets flag 101, so that the group does
-- not come again and the door is open on later visits.
be:sd("MODELCTRL", "g_d1door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:FLGset(101, 1)
