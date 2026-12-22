-- gene06.lua
-- When enemy group 6 is finished, opens door 4 and removes the invisible wall in it. Sets flag 137, so that the group
-- does not come again and the door is already open on a later visit.
be:sd("MODELCTRL", "g_dtdoor", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(137, 1)
