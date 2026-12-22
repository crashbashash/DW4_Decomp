-- gene28.lua
-- When enemy group 28 is finished, powers on the boss gate and marks it as working. Sets flag 159, so that the group
-- does not come again and the gate is already on at a later visit.
be:sd("MODELCTRL", "g_dbossgate", 0, "SQ_POWERON", 30)
g_bossgate = 1
be:FLGset(159, 1)
