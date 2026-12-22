-- gene14.lua
-- When enemy group 14 is finished, opens door 4, lets players through its invisible wall and sets flag 269, which the
-- area script for group 14 checks to be off before it acts.
be:sd("MODELCTRL", "g_d4door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(269, 1)
