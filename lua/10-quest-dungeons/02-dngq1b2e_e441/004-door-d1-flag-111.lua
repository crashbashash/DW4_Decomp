-- gene02.lua
-- When enemy group 2 is finished, opens door 1 and removes the invisible wall in it. Sets flag 111, so that the door
-- is open from the start on a later visit and the group does not come again.
be:sd("MODELCTRL", "g_d1door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:FLGset(111, 1)
