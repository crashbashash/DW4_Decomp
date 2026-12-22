-- ded_g_d3bkwall.lua
-- Runs when one of the three breakable walls is destroyed: sets its flag (136, 137 or 138) so that the wall stays
-- gone, and sets off the g_dcap objects that belong to it; for walls 0 and 1 only while flag 116 or 118 is off.
local local_0
if be:MDLgetRamNo() == 0 then
    be:FLGset(136, 1)
    if be:FLGisOn(116) == 0 then
        be:sd("MODELCTRL", "g_dcap", 0, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(137, 1)
    if be:FLGisOn(118) == 0 then
        be:sd("MODELCTRL", "g_dcap", 1, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 2 then
    be:FLGset(138, 1)
    for ramNo = 2, 7 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
