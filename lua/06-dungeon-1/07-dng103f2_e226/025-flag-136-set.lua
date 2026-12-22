-- gene14.lua
-- When enemy group 14 is finished, opens door 7 and sets flag 136, so that the group does not come again and the door
-- is already open the next time the stage starts.
be:sd("MODELCTRL", "g_dtdoor", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:FLGset(136, 1)
