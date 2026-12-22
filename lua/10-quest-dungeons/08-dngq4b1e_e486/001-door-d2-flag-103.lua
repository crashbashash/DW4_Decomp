-- gene04.lua
-- When enemy group 4 is finished, opens door 4 and its invisible wall, then sets flag 103, which keeps the group from
-- being started again and the door open on a later entry.
be:sd("MODELCTRL", "g_d2door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(103, 1)
