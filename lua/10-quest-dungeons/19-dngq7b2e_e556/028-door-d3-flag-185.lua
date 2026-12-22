-- gene20.lua
-- When enemy group 20 is finished, opens door 16 and removes its invisible wall. Sets flag 185, which keeps the group
-- from being started again and the door open when the stage is next entered.
be:FLGset(185, 1)
be:sd("MODELCTRL", "g_d3door", 16, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall17", 0, "OFFHIT", 45)
