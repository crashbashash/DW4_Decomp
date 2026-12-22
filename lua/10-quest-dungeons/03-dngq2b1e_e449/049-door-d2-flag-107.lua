-- gene08.lua
-- When enemy group 8 is finished, opens door 4 and removes the invisible wall in it. Sets flag 107, which keeps the
-- group from coming again and the door open when the stage is loaded anew.
be:sd("MODELCTRL", "g_d2door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(107, 1)
