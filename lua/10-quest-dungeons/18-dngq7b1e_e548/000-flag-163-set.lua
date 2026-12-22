-- ded_g_d3bkwall.lua
-- When one of the three g_d3bkwall walls is destroyed, sets its flag (163, 164 or 165) so that it is not placed
-- again, and plays SQ_DDMG on the g_dcap objects there: 0 to 7 for wall 0, 8 to 10 for whichever of walls 1 and 2
-- falls first.
local local_0
if be:MDLgetRamNo() == 0 then
    be:FLGset(163, 1)
    for ramNo = 0, 7 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(164, 1)
    if be:FLGisOn(165) ~= 1 then
        for ramNo = 8, 10 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
elseif be:MDLgetRamNo() == 2 then
    be:FLGset(165, 1)
    if be:FLGisOn(164) ~= 1 then
        for ramNo = 8, 10 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
end
