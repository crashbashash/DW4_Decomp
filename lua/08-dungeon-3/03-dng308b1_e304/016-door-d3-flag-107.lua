-- gene08.lua
-- Runs when enemy group 8 is finished: opens door 1, removes the invisible wall in front of it and sets flag 107,
-- which keeps the door open and the group from starting again.
be:sd("MODELCTRL", "g_d3door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:FLGset(107, 1)
