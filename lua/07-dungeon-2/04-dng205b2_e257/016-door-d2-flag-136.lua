-- gene04.lua
-- When enemy group 4 is finished, opens door 2 and sets flag 136, by which the stage start shows the door as already
-- open.
be:sd("MODELCTRL", "g_d2door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:FLGset(136, 1)
