-- ded_g_d2bkwall.lua
-- When one of the two breakable walls is destroyed, breaks the g_dcap objects that belong to it and sets flag 138
-- (wall 0) or flag 139 (wall 1), so that wall and objects are not put there again when the stage starts.
local local_0
if be:MDLgetRamNo() == 0 then
    be:FLGset(138, 1)
    for ramNo = 0, 2 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(139, 1)
    for ramNo = 3, 12 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
