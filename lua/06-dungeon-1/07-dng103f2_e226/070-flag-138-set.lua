-- gene16.lua
-- When enemy group 16 is finished, switches on the boss gate so that the exit to the boss works. Sets flag 138, which
-- keeps the gate on when the stage is loaded again and the group from coming back.
be:sd("MODELCTRL", "g_dbossgate", 0, "SQ_POWERON", 30)
g_bossgate = 1
be:FLGset(138, 1)
