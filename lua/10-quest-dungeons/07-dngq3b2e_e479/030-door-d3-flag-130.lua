-- gene09.lua
-- When enemy group 9 is finished, opens door 6, takes away its invisible wall and sets flag 130, so that the door is
-- not shut and the group not started again.
be:sd("MODELCTRL", "g_d3door", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
be:FLGset(130, 1)
