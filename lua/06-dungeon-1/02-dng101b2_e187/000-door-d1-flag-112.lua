-- gene01.lua
-- When enemy group 1 is finished, opens door 0 and lets the players pass its invisible wall. Sets flag 112, so that
-- the group does not come again and the door is already open on a later visit.
be:sd("MODELCTRL", "g_d1door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:FLGset(112, 1)
