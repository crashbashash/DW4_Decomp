-- ded_g_d2bkwall.lua
-- Runs when one of the breakable walls 0 to 4 is destroyed and sets its flag (141 to 145), so that start.lua does not
-- put it back. Walls 0 and 1 stand around one hidden spot, walls 2 to 4 around another. The first wall of a set to
-- fall also removes the g_dcap objects, flat lids that hide the spot behind the walls.
if be:MDLgetRamNo() == 0 then
    be:FLGset(141, 1)
    -- Walls 0 and 1 stand on two sides of lid 0. If the other wall fell earlier, the lid is already gone.
    if be:FLGisOn(142) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 0, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(142, 1)
    if be:FLGisOn(141) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 0, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 2 then
    be:FLGset(143, 1)
    -- Walls 2, 3 and 4 stand around lids 1 and 2; only the first of the three to fall removes them.
    if be:FLGisOn(144) ~= 1 and be:FLGisOn(145) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 1, "SQ_DDMG")
        be:sd("MODELCTRL", "g_dcap", 2, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 3 then
    be:FLGset(144, 1)
    if be:FLGisOn(143) ~= 1 and be:FLGisOn(145) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 1, "SQ_DDMG")
        be:sd("MODELCTRL", "g_dcap", 2, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 4 then
    be:FLGset(145, 1)
    if be:FLGisOn(143) ~= 1 and be:FLGisOn(144) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 1, "SQ_DDMG")
        be:sd("MODELCTRL", "g_dcap", 2, "SQ_DDMG")
    end
end
