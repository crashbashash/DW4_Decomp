-- ded_g_d1bkwall.lua
-- When the wall g_d1bkwall is destroyed, breaks the g_dcap objects 0 to 6 with it and sets flag 129, so that the wall
-- is not put up again when the stage is next loaded.
local local_0
for ramNo = 0, 6 do
    be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
end
be:FLGset(129, 1)
