-- gene05.lua
-- When enemy group 5 is finished, opens door 7 and removes its invisible wall. Sets flag 114, which keeps the group
-- from being started again and the door open on a later visit.
be:sd("MODELCTRL", "g_d1door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:FLGset(114, 1)
