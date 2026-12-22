-- ded_g_d3bkwall.lua
-- Runs when the breakable wall is destroyed: sets flag 113, so that the wall and the seven g_dcap objects are not
-- placed again, and makes those seven objects play their destruction sequence too.
local local_0
be:FLGset(113, 1)
for ramNo = 0, 6 do
    be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
end
