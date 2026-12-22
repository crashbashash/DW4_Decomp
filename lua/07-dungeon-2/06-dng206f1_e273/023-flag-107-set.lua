-- gene08.lua
-- Runs when enemy group 8 is finished: opens door 15 and sets flag 107, so that the group does not come again and the
-- door stays open.
be:sd("MODELCTRL", "g_dtdoor", 15, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall16", 0, "OFFHIT", 45)
be:FLGset(107, 1)
