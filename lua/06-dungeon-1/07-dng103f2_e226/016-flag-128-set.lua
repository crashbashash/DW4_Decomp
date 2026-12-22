-- gene06.lua
-- When enemy group 6 is finished, opens door 1 and sets flag 128, so that the group does not come again and the door
-- is already open the next time the stage starts.
be:sd("MODELCTRL", "g_dtdoor", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:FLGset(128, 1)
