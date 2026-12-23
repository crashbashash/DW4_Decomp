-- ded_g_d3bkwall.lua
-- Called by the breaking sequence of a breakable wall (g_d3bkwall). Sets flag 135 for wall 0 or 136 for wall 1, so
-- that start.lua does not put the wall and its g_dcap objects there again on later visits. These objects are flat
-- lids that hide the room behind the wall; they vanish with it: 0 to 11 for wall 0, number 12 for wall 1.
local local_0
if be:MDLgetRamNo() == 0 then
    be:FLGset(135, 1)
    -- The variable g_dcap is 1 once lids 0 to 11 are gone; matg05.lua also removes them when a player enters the area
    -- of enemy group 5.
    if g_dcap ~= 1 then
        for ramNo = 0, 11 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
        g_dcap = 1
    end
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(136, 1)
    -- Wall 1 has a single lid, number 12.
    be:sd("MODELCTRL", "g_dcap", 12, "SQ_DDMG")
end
