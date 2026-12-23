-- ded_g_d3bkwall.lua
-- Runs when the breakable wall g_d3bkwall breaks. For copy 0 it sets flag 248, so that start.lua does not place the
-- wall again, and takes away the four g_dcap objects, flat lids that hide the place behind it. If enemy group 12 is
-- already finished (flag 177), gene12.lua has removed the lids or they were never placed, so nothing is left to do.
if be:MDLgetRamNo() == 0 then
    be:FLGset(248, 1)
    if be:FLGisOn(177) ~= 1 then
        for ramNo = 0, 3 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
end
