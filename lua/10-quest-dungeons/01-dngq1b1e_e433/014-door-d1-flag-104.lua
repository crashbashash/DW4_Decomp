-- gene05.lua
-- When enemy group 5 is finished, opens door 4 and removes its invisible wall. Sets flag 104, so that the group does
-- not come again and the door is open on later visits.
be:sd("MODELCTRL", "g_d1door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(104, 1)
