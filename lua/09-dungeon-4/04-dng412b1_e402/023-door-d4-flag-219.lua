-- gene09.lua
-- When enemy group 9 is finished, opens door 7 and makes its invisible wall passable. Sets flag 219, so that box
-- groups 4 and 7 no longer start these enemies and the door is already open the next time the stage starts.
be:FLGset(219, 1)
be:sd("MODELCTRL", "g_d4door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
