-- gene09.lua
-- When enemy group 9 is finished, opens door 3 and sets flag 131, so that the group does not come again and the door
-- is already open the next time the stage starts.
be:sd("MODELCTRL", "g_dtdoor", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:FLGset(131, 1)
