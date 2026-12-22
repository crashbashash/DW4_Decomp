-- gene03.lua
-- When enemy group 3 is finished, gives power to the Gate Disk pad and sets flag 135, so that the pad still works on
-- a later visit and the group does not come again.
be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON", 30)
g_security = 1
be:FLGset(135, 1)
