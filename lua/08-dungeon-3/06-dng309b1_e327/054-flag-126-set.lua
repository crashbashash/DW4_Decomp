-- ded_g_d3bkwall.lua
-- When the breakable wall g_d3bkwall is destroyed, sets flag 126, which keeps the wall from being placed again, and
-- plays the SQ_DDMG sequence on the g_dcap objects 0 to 14. The check of flag 111 always passes, since 0 counts as
-- true in Lua 4.
local local_0
be:FLGset(126, 1)
if be:FLGisOn(111) then
    for ramNo = 0, 14 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
