-- gene05.lua
-- When enemy group 5 is finished, opens door 0 and its invisible wall and sets flag 260. With the flag on, the group
-- is not started again and the door is already open when the stage is loaded.
be:sd("MODELCTRL", "g_d4door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:FLGset(260, 1)
