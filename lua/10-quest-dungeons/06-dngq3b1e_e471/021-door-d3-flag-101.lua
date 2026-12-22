-- gene02.lua
-- Runs when enemy group 2 is finished: opens door 0, takes its invisible wall away and sets flag 101, so that the
-- group does not come again and the door is open from the start on later visits.
be:sd("MODELCTRL", "g_d3door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:FLGset(101, 1)
