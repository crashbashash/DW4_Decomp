-- ded_g_d4bkwall.lua
-- When one of the two breakable walls is destroyed, sets flag 249 (wall 0) or flag 250 (wall 1), so that this wall is
-- not placed again on a later visit. Also plays the damage sequence SQ_DDMG on all the g_dcap objects.
local local_0
if be:MDLgetRamNo() == 0 then
    be:FLGset(249, 1)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(250, 1)
end
for ramNo = 0, 20 do
    be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
end
