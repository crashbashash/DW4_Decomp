-- gene11.lua
-- When enemy group 11 is finished, opens door 5 and removes the invisible wall in it. Sets flag 127, which keeps the
-- group from coming again and the door open on later visits.
be:sd("MODELCTRL", "g_d4door", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:FLGset(127, 1)
