-- gene11.lua
-- When enemy group 11 is finished, opens door 7 and removes the invisible wall in it. Sets flag 149, so that the
-- group is not started again and button 2 is no longer powered on when the stage loads.
be:sd("MODELCTRL", "g_d1door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:FLGset(149, 1)
