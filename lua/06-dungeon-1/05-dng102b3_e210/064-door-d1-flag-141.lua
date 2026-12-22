-- gene03.lua
-- When enemy group 3 is finished, opens door 2 and lets players pass its invisible wall. Sets flag 141, which keeps
-- the group from coming again and the door open from the stage's start.
be:sd("MODELCTRL", "g_d1door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:FLGset(141, 1)
