-- gene09.lua
-- When enemy group 9 is finished, opens door 5 and removes the invisible wall in it. Sets flag 147, which keeps the
-- door open and the group from being started again.
be:sd("MODELCTRL", "g_d1door", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:FLGset(147, 1)
