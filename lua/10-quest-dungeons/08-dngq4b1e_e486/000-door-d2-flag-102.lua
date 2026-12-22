-- gene03.lua
-- When enemy group 3 is finished, opens door 3 and its invisible wall, then sets flag 102, which keeps the group from
-- being started again and the door open on a later entry.
be:sd("MODELCTRL", "g_d2door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:FLGset(102, 1)
