-- gene12.lua
-- When enemy group 12 is finished, opens door 11 and takes away its invisible wall. Sets flag 177, which keeps the
-- group from being started again and the door open when the stage is loaded again. If the breakable wall g_d3bkwall 0
-- still stands, the g_dcap lids behind it are removed too.
local local_0
be:FLGset(177, 1)
be:sd("MODELCTRL", "g_d3door", 11, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT", 45)
-- Flag 248: the breakable wall 0 has been destroyed, which already took the lids away.
if be:FLGisOn(248) ~= 1 then
    for ramNo = 0, 3 do
        -- The four g_dcap objects are flat lids that hide the place behind the wall; SQ_DDMG makes them vanish.
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
