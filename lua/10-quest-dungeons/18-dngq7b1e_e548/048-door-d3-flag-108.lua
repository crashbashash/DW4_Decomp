-- gene09.lua
-- When enemy group 9 is finished, opens door 7 and removes the invisible wall in it. Sets flag 108, which keeps the
-- group from coming again and the door open when the stage is next entered.
be:FLGset(108, 1)
be:sd("MODELCTRL", "g_d3door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
