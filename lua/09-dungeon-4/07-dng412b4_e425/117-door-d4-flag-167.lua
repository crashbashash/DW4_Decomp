-- gene05.lua
-- When enemy group 5 is finished, opens door 2 and removes its invisible wall. Sets flag 167, so that the group does
-- not come again and the door is already open when the stage is next started.
be:sd("MODELCTRL", "g_d4door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:FLGset(167, 1)
