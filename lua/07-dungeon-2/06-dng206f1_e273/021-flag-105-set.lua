-- gene06.lua
-- Runs when enemy group 6 is finished: opens door 12 and sets flag 105, so that the group does not come again and the
-- door stays open.
be:sd("MODELCTRL", "g_dtdoor", 12, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT", 45)
be:FLGset(105, 1)
