-- gene07.lua
-- When enemy group 7 is finished, opens door 3 and removes the invisible wall in it. Sets flag 106, which keeps the
-- group from coming again and the door open when the stage is loaded anew.
be:sd("MODELCTRL", "g_d2door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:FLGset(106, 1)
