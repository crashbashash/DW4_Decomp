-- gene04.lua
-- When enemy group 4 is finished, opens doors 4 and 6 and removes their invisible walls. Sets flag 113, which makes
-- the start script show door 6 as already open on a later visit.
be:sd("MODELCTRL", "g_d1door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d1door", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
be:FLGset(113, 1)
