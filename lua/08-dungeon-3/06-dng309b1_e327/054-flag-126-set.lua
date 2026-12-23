-- ded_g_d3bkwall.lua
-- Runs when the breakable wall g_d3bkwall is destroyed. Sets flag 126, with which the start script no longer places
-- the wall, and plays the breaking-up sequence SQ_DDMG on the g_dcap objects 0 to 14, the flat lids that hide the
-- room behind the wall, so that they vanish with it.
local local_0
be:FLGset(126, 1)
-- Flag 111: enemy group 12 is finished and door 4 open. The check always passes, since 0 counts as true in Lua 4.
if be:FLGisOn(111) then
    for ramNo = 0, 14 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
