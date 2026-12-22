-- mate01.lua
-- When a player enters the area for the first time, sets off falling-rock object 1 (g_rockdownz01). Sets flag 338,
-- which keeps it from being triggered again and from being placed when the stage starts.
if be:MATisPlayer() == 1 and be:FLGisOn(338) == 0 then
    be:sd("MODELCTRL", "g_rockdownz01", 1, "SQ_POWERON")
    be:sd("MODELCTRL", "g_rockdownz01", 1, "SQ_ATCK1", 15)
    be:FLGset(338, 1)
end
