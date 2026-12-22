-- mate04.lua
-- When a player enters the area for the first time, falling rock 4 is set off and enemy group 55 is restarted. Sets
-- flag 341, which keeps the rock from being placed again when the stage is loaded.
if be:MATisPlayer() == 1 and be:FLGisOn(341) == 0 then
    be:sd("MODELCTRL", "g_rockdownz01", 4, "SQ_POWERON")
    be:sd("MODELCTRL", "g_rockdownz01", 4, "SQ_ATCK1", 15)
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-55")
    be:FLGset(341, 1)
end
