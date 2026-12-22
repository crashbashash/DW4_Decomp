-- gene11.lua
-- Runs when enemy group 11 is finished: opens door 5 and removes its invisible wall. Sets flag 110, which keeps the
-- group from starting again and the door open on later visits.
be:sd("MODELCTRL", "g_d4door", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:FLGset(110, 1)
