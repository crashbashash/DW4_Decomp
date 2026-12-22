-- gene12.lua
-- When enemy group 12 is finished, opens door 10 and sets flag 145, so that the group does not come again and the
-- door is already open when the stage is next loaded.
be:sd("MODELCTRL", "g_d4door", 10, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
be:FLGset(145, 1)
