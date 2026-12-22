-- gene09.lua
-- When enemy group 9 is finished, opens door 4 and makes its invisible wall passable. Sets flag 108, which keeps the
-- door open and the group from coming again.
be:sd("MODELCTRL", "g_d1door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(108, 1)
