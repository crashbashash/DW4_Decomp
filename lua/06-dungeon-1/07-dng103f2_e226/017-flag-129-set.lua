-- gene07.lua
-- When enemy group 7 is finished, opens door 2 and sets flag 129, so that the group does not come again and the door
-- is already open the next time the stage starts.
be:sd("MODELCTRL", "g_dtdoor", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:FLGset(129, 1)
