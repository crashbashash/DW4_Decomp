-- gene03.lua
-- When enemy group 3 is finished, opens door 8 and takes away the invisible wall in it. Sets flag 151, which keeps
-- the door open on later visits and the group from coming again.
be:sd("MODELCTRL", "g_dtdoor", 8, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT", 45)
be:FLGset(151, 1)
