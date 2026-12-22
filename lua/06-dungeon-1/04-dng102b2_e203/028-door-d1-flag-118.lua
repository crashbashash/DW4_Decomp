-- gene04.lua
-- When enemy group 4 is finished, opens door 3 and lifts the invisible wall in it. Sets flag 118, which keeps the
-- door open on later visits and group 4 from coming again.
be:sd("MODELCTRL", "g_d1door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:FLGset(118, 1)
