-- gene15.lua
-- When enemy group 15 is finished, opens door 4 and sets flag 141, which keeps the door open on later visits and the
-- group from coming again.
be:sd("MODELCTRL", "g_d3door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(141, 1)
