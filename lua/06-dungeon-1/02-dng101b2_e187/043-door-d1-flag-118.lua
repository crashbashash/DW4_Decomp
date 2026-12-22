-- gene07.lua
-- When enemy group 7 is finished, opens door 3 and removes the invisible wall in front of it. Sets flag 118, so that
-- the door is open from the start later on and the group does not come again.
be:sd("MODELCTRL", "g_d1door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:FLGset(118, 1)
