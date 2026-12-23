-- ded_g_d3bkwall.lua
-- Runs when one of the three breakable walls is destroyed, called by its sequence SQ_DDMG. Sets the wall's flag (136,
-- 137 or 138), so that start.lua does not put it up again, and takes away the g_dcap objects, flat lids that hid what
-- is behind the wall.
local local_0
if be:MDLgetRamNo() == 0 then
    be:FLGset(136, 1)
    -- Flag 116: enemy group 3 is beaten. Then lid 0 is already gone, taken away by gene03.lua or left out by
    -- start.lua.
    if be:FLGisOn(116) == 0 then
        be:sd("MODELCTRL", "g_dcap", 0, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(137, 1)
    -- The same with flag 118: enemy group 5 is beaten and lid 1 already gone.
    if be:FLGisOn(118) == 0 then
        be:sd("MODELCTRL", "g_dcap", 1, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 2 then
    be:FLGset(138, 1)
    -- Six lids cover the space behind wall 2; no enemy group takes them away, only this wall.
    for ramNo = 2, 7 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
