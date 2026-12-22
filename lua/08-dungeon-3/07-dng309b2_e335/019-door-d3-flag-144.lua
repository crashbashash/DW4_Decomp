-- gene18.lua
-- When enemy group 18 is finished, opens door 5 and sets flag 144, which keeps the door open on later visits and the
-- group from coming again.
be:sd("MODELCTRL", "g_d3door", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:FLGset(144, 1)
