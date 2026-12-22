-- gene10.lua
-- When enemy group 10 is finished, opens door 7 and removes the invisible wall in it (doorwall08). Sets flag 129,
-- which keeps the group from starting again and has the door already open when the stage begins.
be:sd("MODELCTRL", "g_d2door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:FLGset(129, 1)
