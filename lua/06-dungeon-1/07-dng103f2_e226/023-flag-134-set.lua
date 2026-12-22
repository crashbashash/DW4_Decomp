-- gene12.lua
-- When enemy group 12 is finished, opens door 6 and sets flag 134, so that the group does not come again and the door
-- is already open the next time the stage starts.
be:sd("MODELCTRL", "g_dtdoor", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
be:FLGset(134, 1)
