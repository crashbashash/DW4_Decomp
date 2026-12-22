-- gene04.lua
-- Runs when enemy group 4 is finished: opens door 0, removes the invisible wall in front of it and sets flag 103,
-- which keeps the door open and the group from starting again.
be:sd("MODELCTRL", "g_d3door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:FLGset(103, 1)
