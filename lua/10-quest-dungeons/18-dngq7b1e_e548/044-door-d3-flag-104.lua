-- gene05.lua
-- When enemy group 5 is finished, opens door 3 and removes the invisible wall in it. Sets flag 104, which keeps the
-- group from coming again and the door open when the stage is next entered.
be:FLGset(104, 1)
be:sd("MODELCTRL", "g_d3door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
