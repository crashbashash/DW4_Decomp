-- mate06.lua
-- When a player enters the area for the first time, falling rock 6 is set off. Sets flag 343, which keeps the rock
-- from being placed again when the stage is loaded.
if be:MATisPlayer() == 1 and be:FLGisOn(343) == 0 then
    be:sd("MODELCTRL", "g_rockdownz01", 6, "SQ_POWERON")
    be:sd("MODELCTRL", "g_rockdownz01", 6, "SQ_ATCK1", 15)
    be:FLGset(343, 1)
end
