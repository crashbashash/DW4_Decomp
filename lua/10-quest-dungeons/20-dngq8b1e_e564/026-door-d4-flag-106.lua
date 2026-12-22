-- gene07.lua
-- When enemy group 7 is finished, opens door 7 and takes its invisible wall away. Sets flag 106, so that the group
-- does not come again and the door is already open when the stage is next entered.
be:FLGset(106, 1)
be:sd("MODELCTRL", "g_d4door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
