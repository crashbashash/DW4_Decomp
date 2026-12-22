-- gene20.lua
-- When enemy group 20 is finished, opens door 14 and removes the invisible wall in it. Sets flag 153, so that the
-- group does not come again and the door is already open when the stage is next loaded.
be:sd("MODELCTRL", "g_d4door", 14, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall15", 0, "OFFHIT", 45)
be:FLGset(153, 1)
