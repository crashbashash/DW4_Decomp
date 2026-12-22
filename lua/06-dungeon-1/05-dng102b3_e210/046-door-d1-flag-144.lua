-- gene06.lua
-- When enemy group 6 is finished, opens door 3 and removes the invisible wall in it. Sets flag 144, which keeps the
-- door open and the group from being started again.
be:sd("MODELCTRL", "g_d1door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:FLGset(144, 1)
