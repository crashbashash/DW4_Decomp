-- gene10.lua
-- Runs when enemy group 10 is finished: opens door 2 and its invisible wall, breaks the g_dcap objects there if
-- breakable wall 5 still stands, and starts enemy group 11. Sets flag 129, which keeps the door open and group 10
-- from coming again.
local local_0
be:sd("MODELCTRL", "g_d2door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
if be:FLGisOn(143) ~= 1 then
    for ramNo = 42, 46 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
be:FLGset(129, 1)
be:sd("GENERATER", nil, -1, "START", "GENE-11")
