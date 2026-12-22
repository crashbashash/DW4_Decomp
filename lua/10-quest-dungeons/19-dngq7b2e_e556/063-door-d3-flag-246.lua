-- matt01.lua
-- Shuts door 6 and its invisible wall the first time all players stand in the area. Sets flag 246, which keeps the
-- door shut when the stage is loaded again.
if be:MATisAllPlayer() == 1 then
    if be:FLGisOn(246) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 6, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall07", 0, "ONHIT")
        be:FLGset(246, 1)
    end
    be:MATsetRun(0)
end
