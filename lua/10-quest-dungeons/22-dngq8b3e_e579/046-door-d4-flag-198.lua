-- gene12.lua
-- When enemy group 12 is finished, opens door 12 and makes its invisible wall passable. Sets flag 198 (group 12
-- beaten), so that the group does not start again and the door is already open on a later visit.
be:FLGset(198, 1)
be:sd("MODELCTRL", "g_d4door", 12, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT", 45)
