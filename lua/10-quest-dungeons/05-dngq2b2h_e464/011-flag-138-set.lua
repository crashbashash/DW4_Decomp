-- ded_g_d2bkwall.lua
-- Runs when one of the six breakable walls (g_d2bkwall) is destroyed: sets that wall's own flag (138 to 143), so that
-- it does not come back, and breaks the g_dcap objects, flat lids that hide the room behind it, unless they are
-- already gone.
local local_0
-- Walls are copies counted from 0. Each has its own flag, 138 for wall 0 to 143 for wall 5, and its own range of
-- g_dcap objects.
if be:MDLgetRamNo() == 0 then
    be:FLGset(138, 1)
    for ramNo = 0, 2 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(139, 1)
    for ramNo = 3, 12 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 2 then
    be:FLGset(140, 1)
    -- Walls 2 and 5 share g_dcap 13 to 22: if wall 5 is already broken (flag 143), they are gone.
    if be:FLGisOn(143) ~= 1 then
        for ramNo = 13, 22 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
elseif be:MDLgetRamNo() == 3 then
    be:FLGset(141, 1)
    -- Flag 131: enemy group 12 is finished. That opened door 3 and already broke these g_dcap objects.
    if be:FLGisOn(131) ~= 1 then
        for ramNo = 23, 29 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
elseif be:MDLgetRamNo() == 4 then
    be:FLGset(142, 1)
    for ramNo = 30, 41 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 5 then
    be:FLGset(143, 1)
    -- Flag 129: enemy group 10 is finished. That opened door 2 and already broke these g_dcap objects.
    if be:FLGisOn(129) ~= 1 then
        for ramNo = 42, 46 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
    -- The g_dcap objects shared with wall 2, unless that wall was broken first (flag 140).
    if be:FLGisOn(140) ~= 1 then
        for ramNo = 13, 22 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
end
