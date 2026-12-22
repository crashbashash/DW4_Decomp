-- ded_g_d2bkwall.lua
-- When one of the three breakable walls is destroyed, remembers it in flag 117, 118 or 119 and destroys the g_dcap
-- objects that belong to it. Walls 1 and 2 share one set, which goes with the first of them to fall.
local local_0
if be:MDLgetRamNo() == 0 then
    be:FLGset(117, 1)
    for ramNo = 0, 10 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(118, 1)
    if be:FLGisOn(119) ~= 1 then
        for ramNo = 11, 33 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
elseif be:MDLgetRamNo() == 2 then
    be:FLGset(119, 1)
    if be:FLGisOn(118) ~= 1 then
        for ramNo = 11, 33 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
end
