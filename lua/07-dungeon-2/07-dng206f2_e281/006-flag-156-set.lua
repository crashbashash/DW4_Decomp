-- gene25.lua
-- When enemy group 25 is finished, opens door 11 and removes the invisible wall in it. Sets flag 156, so that the
-- group does not come again and the door is already open on a later visit.
be:sd("MODELCTRL", "g_dtdoor", 11, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT", 45)
be:FLGset(156, 1)
