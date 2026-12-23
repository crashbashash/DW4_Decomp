-- gene12.lua
-- When enemy group 12 is finished, opens door 4 and removes its invisible wall. Sets flag 111, so that matg12.lua
-- does not start the group again and start.lua shows the door already open. Also takes away the 15 g_dcap objects,
-- flat lids that hide a room behind the breakable wall g_d3bkwall.
local local_0
be:sd("MODELCTRL", "g_d3door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(111, 1)
-- Flag 126: the breakable wall is destroyed. The test is always true, as 0 counts as true in Lua 4, so the lids go
-- whether or not the wall still stands.
if be:FLGisOn(126) then
    for i = 0, 14 do
        -- SQ_DDMG makes a lid vanish; ded_g_d3bkwall.lua does the same when the wall is destroyed.
        be:sd("MODELCTRL", "g_dcap", i, "SQ_DDMG", 30)
    end
end
