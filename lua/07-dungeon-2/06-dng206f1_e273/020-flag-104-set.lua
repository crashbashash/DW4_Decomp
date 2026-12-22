-- gene05.lua
-- Runs when enemy group 5 is finished: opens door 10 and sets flag 104, so that the group does not come again and the
-- door stays open.
be:sd("MODELCTRL", "g_dtdoor", 10, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
be:FLGset(104, 1)
