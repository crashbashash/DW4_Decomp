-- ded_g_dtbkwall.lua
-- Runs when the breakable wall g_dtbkwall is destroyed: sets flag 169, so that the wall is not put up again on a
-- later visit, and plays the destruction sequence of the g_dcap objects 0 to 4.
local local_0
be:FLGset(169, 1)
for ramNo = 0, 4 do
    be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
end
