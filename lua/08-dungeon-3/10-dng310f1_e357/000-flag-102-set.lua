-- gene03.lua
-- When enemy group 3 is finished, opens door 3 and makes its invisible wall passable. Sets flag 102, which keeps the
-- group from coming again and the door open on a later visit.
be:sd("MODELCTRL", "g_dtdoor", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:FLGset(102, 1)
