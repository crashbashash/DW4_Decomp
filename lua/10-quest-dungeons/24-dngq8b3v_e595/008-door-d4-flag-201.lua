-- gene15.lua
-- When enemy group 15 is finished, opens door 15 and takes away its invisible wall. Sets flag 201, so that the group
-- does not come again and the door is already open when the stage is next started.
be:FLGset(201, 1)
be:sd("MODELCTRL", "g_d4door", 15, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall16", 0, "OFFHIT", 45)
