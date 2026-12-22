-- ded_g_d4bkwall.lua
-- When the breakable wall g_d4bkwall (copy 0) is destroyed, sets flag 103 (wall broken). If flag 104 is still off, it
-- also plays the SQ_DDMG sequence on the five g_dcap objects and sets that flag.
local local_0
if be:MDLgetRamNo() == 0 then
    be:FLGset(103, 1)
    if be:FLGisOn(104) ~= 1 then
        for ramNo = 0, 4 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
        be:FLGset(104, 1)
    end
end
