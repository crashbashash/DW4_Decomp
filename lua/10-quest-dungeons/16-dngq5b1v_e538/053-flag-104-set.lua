-- ded_g_d1bkwall.lua
-- Runs when one of the seven breakable walls (g_d1bkwall) is destroyed, called by its sequence SQ_DDMG. Sets the
-- wall's flag, 104 to 110 for walls 0 to 6, so that start.lua does not place it again, and takes away the g_dcap
-- objects, flat lids that hid the area behind it.
local local_0
if be:MDLgetRamNo() == 0 then
    be:FLGset(104, 1)
    -- Flag 102: door 0 was opened with its button. It leads to the same place, so the lids are already gone.
    if be:FLGisOn(102) ~= 1 then
        for ramNo = 0, 1 do
            -- SQ_DDMG makes a lid break up and vanish.
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(105, 1)
    -- Flag 103 is the same for door 1 and lids 2 and 3.
    if be:FLGisOn(103) ~= 1 then
        for ramNo = 2, 3 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
-- Walls 2 to 6 have lids of their own that no button removes, so nothing needs to be asked.
elseif be:MDLgetRamNo() == 2 then
    be:FLGset(106, 1)
    for ramNo = 4, 23 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
    -- One more lid of this area, numbered apart from the others.
    be:sd("MODELCTRL", "g_dcap", 74, "SQ_DDMG")
elseif be:MDLgetRamNo() == 3 then
    be:FLGset(107, 1)
    for ramNo = 24, 43 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 4 then
    be:FLGset(108, 1)
    for ramNo = 75, 115 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 5 then
    be:FLGset(109, 1)
    for ramNo = 116, 117 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 6 then
    be:FLGset(110, 1)
    for ramNo = 118, 161 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
