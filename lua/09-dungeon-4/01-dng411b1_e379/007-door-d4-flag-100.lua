-- gene01.lua
-- When enemy group 1 is finished, opens door 0 and shortly after removes the invisible wall in it. Sets flag 100,
-- which keeps the door open and the group from coming again.
be:sd("MODELCTRL", "g_d4door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:FLGset(100, 1)
