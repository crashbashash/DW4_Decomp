-- gene09.lua
-- When enemy group 9 is finished, opens door 10 and removes the invisible wall in it. Sets flag 141, so that the
-- group does not come again and the door is already open when the stage is next entered.
be:sd("MODELCTRL", "g_d2door", 10, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
be:FLGset(141, 1)
