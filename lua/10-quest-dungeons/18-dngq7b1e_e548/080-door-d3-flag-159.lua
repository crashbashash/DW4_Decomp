-- matt01.lua
-- When all players stand in the area, shuts door 1 and makes its invisible wall solid, then sets flag 159 (door 1 is
-- shut). Does nothing if door 0 or door 1 has already been shut (flag 158 or 159).
if be:MATisAllPlayer() == 1 then
    if be:FLGisOn(158) + be:FLGisOn(159) == 0 then
        be:sd("MODELCTRL", "g_d3door", 1, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall02", 0, "ONHIT")
        be:FLGset(159, 1)
    end
    be:MATsetRun(0)
end
