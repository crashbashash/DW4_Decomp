-- gene04.lua
-- When enemy group 4 is finished, opens door 4 and removes the invisible wall in it. Sets flag 103, which keeps the
-- group from being started again and the door open when the stage is loaded again.
be:sd("MODELCTRL", "g_d2door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(103, 1)
