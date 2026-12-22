-- gene07.lua
-- When enemy group 7 is finished, opens door 11 and removes its invisible wall. Sets flag 181, so that the group does
-- not come again.
be:sd("MODELCTRL", "g_d2door", 11, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT", 45)
be:FLGset(181, 1)
