-- gene02.lua
-- Runs when enemy group 2 is finished: opens door 0 and its invisible wall, and sets flag 121, so that the group is
-- not started again and the door is open on a later visit.
be:sd("MODELCTRL", "g_d2door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:FLGset(121, 1)
