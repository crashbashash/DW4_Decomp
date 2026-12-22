-- gene11.lua
-- Runs when enemy group 11 is finished and sets flag 159, so that the group does not come again. If flag 158 (enemy
-- group 10 finished) is already on, the boss gate is powered on.
if be:FLGisOn(158) == 1 then
    be:sd("MODELCTRL", "g_dbossgate", 0, "SQ_POWERON", 30)
    g_bossgate = 1
end
be:FLGset(159, 1)
