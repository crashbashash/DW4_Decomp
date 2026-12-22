-- ded_g_d2bkwall.lua
-- Runs when one of the four breakable walls is destroyed: sets its flag (216 to 219), so that the wall is not put up
-- again when the stage is next set up, and makes the g_dcap objects that belong to it play their SQ_DDMG sequence.
local ramNo
if be:MDLgetRamNo() == 0 then
    be:FLGset(216, 1)
    for ramNo2 = 8, 10 do
        be:sd("MODELCTRL", "g_dcap", ramNo2, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(217, 1)
    for ramNo2 = 11, 12 do
        be:sd("MODELCTRL", "g_dcap", ramNo2, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 2 then
    be:FLGset(218, 1)
    for ramNo2 = 0, 7 do
        be:sd("MODELCTRL", "g_dcap", ramNo2, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 3 then
    be:FLGset(219, 1)
    ramNo = 13
    be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
end
