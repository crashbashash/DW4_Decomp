-- gene23.lua
-- When enemy group 23 is finished, opens door 17 and takes its invisible wall away. Sets flag 122, so that the group
-- does not come again and the door is already open when the stage is next entered.
be:FLGset(122, 1)
be:sd("MODELCTRL", "g_d4door", 17, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall18", 0, "OFFHIT", 45)
