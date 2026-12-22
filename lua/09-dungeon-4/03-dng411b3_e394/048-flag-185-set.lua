-- ded_g_d4bkwall.lua
-- When a breakable wall is destroyed, breaks the g_dcap objects that belong to it and sets a flag so that wall and
-- objects do not appear again: flag 185 for wall 0, flag 186 for wall 1.
local local_0
if be:MDLgetRamNo() == 0 then
    be:FLGset(185, 1)
    be:sd("MODELCTRL", "g_dcap", 0, "SQ_DDMG")
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(186, 1)
    for ramNo = 33, 37 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
