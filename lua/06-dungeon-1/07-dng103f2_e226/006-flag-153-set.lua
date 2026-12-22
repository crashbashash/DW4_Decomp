-- ded_g_dtbkwall.lua
-- When one of the two breakable walls (g_dtbkwall) is destroyed, sets flag 153 for wall 0 or flag 154 for wall 1, so
-- that it is not placed again. If it is the first of the two, the four g_dcap objects also play their damage
-- sequence.
local local_0
if be:FLGisOn(153) + be:FLGisOn(154) == 0 then
    for ramNo = 0, 3 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
if be:MDLgetRamNo() == 0 then
    be:FLGset(153, 1)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(154, 1)
end
