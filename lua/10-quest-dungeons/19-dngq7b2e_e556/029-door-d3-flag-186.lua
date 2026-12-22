-- gene21.lua
-- When enemy group 21 is finished, opens door 17 and removes its invisible wall. Sets flag 186, which keeps the group
-- from being started again and the door open when the stage is next entered.
be:FLGset(186, 1)
be:sd("MODELCTRL", "g_d3door", 17, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall18", 0, "OFFHIT", 45)
