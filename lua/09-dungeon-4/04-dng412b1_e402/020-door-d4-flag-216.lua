-- gene06.lua
-- When enemy group 6 is finished, opens door 5 and makes its invisible wall passable. Sets flag 216, so that the
-- group does not come again and the door is already open the next time the stage starts.
be:sd("MODELCTRL", "g_d4door", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:FLGset(216, 1)
