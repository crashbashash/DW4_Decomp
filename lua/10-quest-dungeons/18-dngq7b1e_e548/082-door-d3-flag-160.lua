-- matt03.lua
-- When all players stand in the area, shuts door 2 and makes its invisible wall solid, then sets flag 160 (door 2 is
-- shut), which also keeps this from happening twice.
if be:MATisAllPlayer() == 1 then
    if be:FLGisOn(160) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 2, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall03", 0, "ONHIT")
        be:FLGset(160, 1)
    end
    be:MATsetRun(0)
end
