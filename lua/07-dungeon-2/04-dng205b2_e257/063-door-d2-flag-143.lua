-- gene11.lua
-- When enemy group 11 is finished, opens door 11 and removes the invisible wall in it. Sets flag 143, so that the
-- group does not come again and the door is already open when the stage is next entered.
be:sd("MODELCTRL", "g_d2door", 11, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT", 45)
be:FLGset(143, 1)
