-- gene10.lua
-- Runs when enemy group 10 is finished: opens door 18 and sets flag 109, so that the group does not come again and
-- the door stays open.
be:sd("MODELCTRL", "g_dtdoor", 18, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall19", 0, "OFFHIT", 45)
be:FLGset(109, 1)
