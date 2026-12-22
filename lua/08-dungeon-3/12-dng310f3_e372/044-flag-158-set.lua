-- gene10.lua
-- When enemy group 10 is finished, sets flag 158 so that the group does not come again. If group 11 is finished too
-- (flag 159), it also powers up the boss gate, which opens the way to the boss stage.
if be:FLGisOn(159) == 1 then
    be:sd("MODELCTRL", "g_dbossgate", 0, "SQ_POWERON", 30)
    g_bossgate = 1
end
be:FLGset(158, 1)
