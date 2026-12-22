-- gene14.lua
-- When enemy group 14 is finished, opens door 8 and removes the invisible wall in it. Sets flag 147, so that the
-- group does not come again and the door is already open when the stage is next loaded.
be:sd("MODELCTRL", "g_d4door", 8, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT", 45)
be:FLGset(147, 1)
