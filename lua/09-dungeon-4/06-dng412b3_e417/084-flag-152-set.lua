-- ded_g_d4bkwall.lua
-- Runs when one of the four breakable walls (g_d4bkwall) is destroyed: sets its flag, 152 to 155, so that the wall is
-- not there again on the next visit, and plays the damage sequence on the g_dcap objects that belong to it.
local local_0
if be:MDLgetRamNo() == 0 then
    be:FLGset(152, 1)
    for ramNo = 18, 48 do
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
elseif be:MDLgetRamNo() == 3 then
    be:FLGset(155, 1)
    for ramNo = 67, 79 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
