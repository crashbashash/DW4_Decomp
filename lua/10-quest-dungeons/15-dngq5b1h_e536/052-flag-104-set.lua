-- ded_g_d1bkwall.lua
-- When one of the four breakable walls (g_d1bkwall) is destroyed, sets its flag, 104 to 107, so that it stays gone,
-- and removes the g_dcap objects behind it; for walls 0 and 1 only if flag 102 or 103 has not been set already.
local local_0
if be:MDLgetRamNo() == 0 then
    be:FLGset(104, 1)
    if be:FLGisOn(102) ~= 1 then
        for ramNo = 0, 1 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(105, 1)
    if be:FLGisOn(103) ~= 1 then
        for ramNo = 2, 3 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
elseif be:MDLgetRamNo() == 2 then
    be:FLGset(106, 1)
    for ramNo = 4, 23 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 3 then
    be:FLGset(107, 1)
    for ramNo = 24, 43 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
