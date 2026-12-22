-- gene18.lua
-- When enemy group 18 is finished, opens door 13 and removes the invisible wall in it. Sets flag 151, so that the
-- group does not come again and the door is already open when the stage is next loaded.
be:sd("MODELCTRL", "g_d4door", 13, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT", 45)
be:FLGset(151, 1)
