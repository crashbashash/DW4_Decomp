-- ded_g_d4bkwall.lua
-- Runs when one of the four breakable walls (g_d4bkwall) is destroyed. Sets the flag of that wall, 152 to 155 for
-- walls 0 to 3, and takes away the g_dcap objects, flat lids that hid the part of the floor plan behind it. With the
-- flag on, start.lua does not place those lids again on later visits.
local local_0
if be:MDLgetRamNo() == 0 then
    be:FLGset(152, 1)
    for ramNo = 18, 48 do
        -- SQ_DDMG is the last sequence of a model: the lid breaks up and vanishes.
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(153, 1)
    for ramNo = 67, 79 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 2 then
    be:FLGset(154, 1)
    for ramNo = 80, 87 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
-- Wall 3 takes away the same lids, 67 to 79, as wall 1; start.lua names the same lids under both flags, 153 and 155.
elseif be:MDLgetRamNo() == 3 then
    be:FLGset(155, 1)
    for ramNo = 67, 79 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
