-- ded_g_d4bkwall.lua
-- When the breakable wall dies, makes the nine g_dcap objects play SQ_DDMG and sets flag 283, so that the wall and
-- the g_dcap objects are not placed again when the stage is next loaded.
local local_0
be:FLGset(283, 1)
for ramNo = 0, 8 do
    be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
end
g_dcap = 1
