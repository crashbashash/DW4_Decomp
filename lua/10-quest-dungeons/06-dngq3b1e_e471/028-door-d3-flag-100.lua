-- gene01.lua
-- Runs when enemy group 1 is finished: opens door 1, takes its invisible wall away and sets flag 100, so that the
-- group does not come again and the door is open from the start on later visits.
be:sd("MODELCTRL", "g_d3door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:FLGset(100, 1)
