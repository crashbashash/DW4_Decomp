-- ded_g_dtbkwall.lua
-- When the breakable wall is destroyed, sends the g_dcap objects 0 to 10 into their destruction sequence too. Sets
-- flag 131; the wall is placed at the stage's start only while that flag is off.
local local_0
be:FLGset(131, 1)
for ramNo = 0, 10 do
    be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
end
