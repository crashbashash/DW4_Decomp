-- matt02.lua
-- Shuts door 5 and its invisible wall the first time all players stand in the area. Sets flag 245, which keeps the
-- door shut when the stage is loaded again.
if be:MATisAllPlayer() == 1 then
    if be:FLGisOn(245) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 5, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall06", 0, "ONHIT")
        be:FLGset(245, 1)
    end
    be:MATsetRun(0)
end
