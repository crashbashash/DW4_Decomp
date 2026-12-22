-- ded_g_d1bkwall.lua
-- When one of the two breakable walls is destroyed, also breaks the g_dcap objects that belong to it: 0 to 7 for wall
-- 0, 8 to 10 for wall 1. Sets flag 170 or 171, so that the wall and its objects are not put up again.
local local_0
if be:MDLgetRamNo() == 0 then
    be:FLGset(170, 1)
    for ramNo = 0, 7 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(171, 1)
    for ramNo = 8, 10 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
