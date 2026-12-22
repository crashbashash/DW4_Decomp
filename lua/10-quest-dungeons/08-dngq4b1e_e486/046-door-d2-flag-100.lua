-- gene01.lua
-- When enemy group 1 is finished, opens door 0, removes its invisible wall and sets flag 100, which keeps the group
-- from coming again and the door open.
be:sd("MODELCTRL", "g_d2door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:FLGset(100, 1)
