-- mate02.lua
-- When a player enters the area for the first time, sets off falling-rock object 2 (g_rockdownz01) and restarts enemy
-- group 53. Sets flag 339, which keeps this from happening again and the object from being placed when the stage
-- starts.
if be:MATisPlayer() == 1 and be:FLGisOn(339) == 0 then
    be:sd("MODELCTRL", "g_rockdownz01", 2, "SQ_POWERON")
    be:sd("MODELCTRL", "g_rockdownz01", 2, "SQ_ATCK1", 15)
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-53")
    be:FLGset(339, 1)
end
