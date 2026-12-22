-- gene20.lua
-- When enemy group 20 is finished, opens door 13 and takes its invisible wall away. Sets flag 119, so that the group
-- does not come again and the door is already open when the stage is next entered.
be:FLGset(119, 1)
be:sd("MODELCTRL", "g_d4door", 13, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT", 45)
