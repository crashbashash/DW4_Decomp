-- gene01.lua
-- When enemy group 1 is finished, opens door 0 and removes its invisible wall. Sets flag 100, which keeps the group
-- from coming again and the door open on a later entry.
be:FLGset(100, 1)
be:sd("MODELCTRL", "g_d4door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
