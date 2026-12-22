-- ded_g_d3bkwall.lua
-- When a breakable wall (g_d3bkwall) is destroyed, sets flag 135 for wall 0 or 136 for wall 1, so that it does not
-- appear again. The g_dcap objects that belong to it, 0 to 11 or number 12, play their damage sequence.
local local_0
if be:MDLgetRamNo() == 0 then
    be:FLGset(135, 1)
    if g_dcap ~= 1 then
        for ramNo = 0, 11 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
        g_dcap = 1
    end
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(136, 1)
    be:sd("MODELCTRL", "g_dcap", 12, "SQ_DDMG")
end
