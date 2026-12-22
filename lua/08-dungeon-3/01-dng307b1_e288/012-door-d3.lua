-- gene07.lua
-- Runs when enemy group 7 is finished: opens door 0 and removes the invisible wall in it. Sets flag 106, which keeps
-- the door open on later visits and the group from being started again.
be:sd("MODELCTRL", "g_d3door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:FLGset(106, 1)
