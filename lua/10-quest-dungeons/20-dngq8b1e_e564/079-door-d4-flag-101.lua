-- gene02.lua
-- When enemy group 2 is finished, opens door 1 and removes its invisible wall. Sets flag 101, which keeps the group
-- from coming again and the door open on a later entry.
be:FLGset(101, 1)
be:sd("MODELCTRL", "g_d4door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
