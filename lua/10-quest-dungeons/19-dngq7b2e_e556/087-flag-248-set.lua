-- ded_g_d3bkwall.lua
-- When copy 0 of the breakable wall g_d3bkwall is destroyed, sets flag 248 so that the wall is not placed again. If
-- enemy group 12 is not yet finished (flag 177 off), the four g_dcap objects also play the sequence SQ_DDMG.
if be:MDLgetRamNo() == 0 then
    be:FLGset(248, 1)
    if be:FLGisOn(177) ~= 1 then
        for ramNo = 0, 3 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
end
