-- mate11.lua
-- When a player steps into the area, sets off falling rock 11, which attacks a quarter of a second later. Sets flag
-- 348, so the rock falls only once and is not placed again.
if be:MATisPlayer() == 1 and be:FLGisOn(348) == 0 then
    be:sd("MODELCTRL", "g_rockdownz01", 11, "SQ_POWERON")
    be:sd("MODELCTRL", "g_rockdownz01", 11, "SQ_ATCK1", 15)
    be:FLGset(348, 1)
end
