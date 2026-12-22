-- gene01.lua
-- When enemy group 1 is finished, opens door 0 and removes the invisible wall in it. Sets flag 110, so that the door
-- is open from the start on a later visit and the group does not come again.
be:sd("MODELCTRL", "g_d1door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:FLGset(110, 1)
