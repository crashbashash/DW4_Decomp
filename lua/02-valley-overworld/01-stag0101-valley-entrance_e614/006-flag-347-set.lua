-- mate10.lua
-- When a player steps into the area, sets off falling rock 10, which attacks a quarter of a second later. Sets flag
-- 347, so the rock falls only once and is not placed again.
if be:MATisPlayer() == 1 and be:FLGisOn(347) == 0 then
    be:sd("MODELCTRL", "g_rockdownz01", 10, "SQ_POWERON")
    be:sd("MODELCTRL", "g_rockdownz01", 10, "SQ_ATCK1", 15)
    be:FLGset(347, 1)
end
