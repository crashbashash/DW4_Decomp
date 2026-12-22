-- gene07.lua
-- Runs when enemy group 7 is finished: opens doors 1 and 2, removes their invisible walls and sets flag 106, which
-- keeps the doors open and the group from coming again.
be:sd("MODELCTRL", "g_d1door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d1door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:FLGset(106, 1)
