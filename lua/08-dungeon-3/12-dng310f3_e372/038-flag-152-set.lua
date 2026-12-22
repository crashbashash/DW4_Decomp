-- gene04.lua
-- When enemy group 4 is finished, opens door 5 and removes its invisible wall. Sets flag 152, which keeps the group
-- from coming again and the door open on later visits.
be:sd("MODELCTRL", "g_dtdoor", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:FLGset(152, 1)
