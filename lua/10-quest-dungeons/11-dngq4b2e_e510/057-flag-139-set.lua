-- ded_g_d2bkwall.lua
-- When one of the two breakable walls (g_d2bkwall) is destroyed, breaks the four g_dcap objects that belong to it.
-- Sets flag 139 for wall 1 or flag 140 for wall 0, so that the wall and its objects are not placed again.
local local_0
if be:MDLgetRamNo() == 1 then
    be:FLGset(139, 1)
    for ramNo = 4, 7 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 0 then
    be:FLGset(140, 1)
    for ramNo = 0, 3 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
