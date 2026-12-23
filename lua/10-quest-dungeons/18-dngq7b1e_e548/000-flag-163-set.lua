-- ded_g_d3bkwall.lua
-- Runs when one of the three breakable g_d3bkwall walls is destroyed. Sets the wall's flag (163, 164 or 165) so that
-- it is not put up again when the stage starts, and removes the g_dcap objects, flat lids that hide the space behind
-- it: 0 to 7 for wall 0, 8 to 10 for walls 1 and 2, which stand at the two ends of the same lids.
local local_0
if be:MDLgetRamNo() == 0 then
    -- Flag 163: wall 0 is broken. While it is off, start.lua puts up the lids of this wall.
    be:FLGset(163, 1)
    for ramNo = 0, 7 do
        -- SQ_DDMG makes a lid break up and vanish, so that the hidden space can be seen.
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(164, 1)
    -- Flag 165: wall 2 is broken. If it fell first, the shared lids 8 to 10 are already gone.
    if be:FLGisOn(165) ~= 1 then
        for ramNo = 8, 10 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
elseif be:MDLgetRamNo() == 2 then
    be:FLGset(165, 1)
    -- The same the other way round: flag 164 means that wall 1 fell first and took the lids away.
    if be:FLGisOn(164) ~= 1 then
        for ramNo = 8, 10 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
end
