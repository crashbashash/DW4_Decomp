-- mate09.lua
-- When a player steps into the area, sets off falling rock 9, which attacks a quarter of a second later. Sets flag
-- 346, so the rock falls only once and is not placed again.
if be:MATisPlayer() == 1 and be:FLGisOn(346) == 0 then
    be:sd("MODELCTRL", "g_rockdownz01", 9, "SQ_POWERON")
    be:sd("MODELCTRL", "g_rockdownz01", 9, "SQ_ATCK1", 15)
    be:FLGset(346, 1)
end
