-- gene04.lua
-- When enemy group 4 is finished, opens door 2 again and removes its invisible wall. Sets flag 103, so that the group
-- does not come again and the door no longer shuts.
be:sd("MODELCTRL", "g_d1door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:FLGset(103, 1)
