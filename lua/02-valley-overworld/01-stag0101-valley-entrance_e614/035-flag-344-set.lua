-- mate07.lua
-- When a player enters the area for the first time, falling rock 7 is set off. Sets flag 344, which keeps the rock
-- from being placed again when the stage is loaded.
if be:MATisPlayer() == 1 and be:FLGisOn(344) == 0 then
    be:sd("MODELCTRL", "g_rockdownz01", 7, "SQ_POWERON")
    be:sd("MODELCTRL", "g_rockdownz01", 7, "SQ_ATCK1", 15)
    be:FLGset(344, 1)
end
