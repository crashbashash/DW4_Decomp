-- gene04.lua
-- When enemy group 4 is finished, opens door 4 and makes its invisible wall passable. Sets flag 103, which keeps the
-- group from coming again and the door open on a later visit.
be:sd("MODELCTRL", "g_dtdoor", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(103, 1)
