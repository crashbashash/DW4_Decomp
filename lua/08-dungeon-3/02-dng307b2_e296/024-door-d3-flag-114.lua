-- gene01.lua
-- Runs when enemy group 1 is finished: opens door 0, switches on the pad for the Gate Disk and sets flag 114, so that
-- the group does not come again and the door stays open.
be:sd("MODELCTRL", "g_d3door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON", 30)
g_security = 1
be:FLGset(114, 1)
