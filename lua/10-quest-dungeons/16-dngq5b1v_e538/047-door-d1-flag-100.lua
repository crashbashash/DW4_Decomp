-- hit_g_dbutton1.lua
-- When a floor button (g_dbutton1) is hit, opens its door: buttons 0 and 1 open doors 2 and 3, buttons 2 and 3 open
-- doors 5 and 7 and shut doors 4 and 6. Sets flag 100, 101, 111 or 112, which keeps the doors that way on the next
-- visit.
local local_0
if be:MDLgetRamNo() == 0 then
    be:sd("MODELCTRL", "g_d1door", 2, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
    be:FLGset(100, 1)
    if be:FLGisOn(101) ~= 1 then
        for ramNo = 44, 73 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
elseif be:MDLgetRamNo() == 1 then
    be:sd("MODELCTRL", "g_d1door", 3, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
    be:FLGset(101, 1)
    if be:FLGisOn(100) ~= 1 then
        for ramNo = 44, 73 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
elseif be:MDLgetRamNo() == 2 then
    be:sd("MODELCTRL", "g_d1door", 4, "SQ_SWOF", 15)
    be:sd("HITLANDMODEL", "doorwall05", 0, "ONHIT")
    be:sd("MODELCTRL", "g_d1door", 5, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
    be:FLGset(111, 1)
elseif be:MDLgetRamNo() == 3 then
    be:sd("MODELCTRL", "g_d1door", 6, "SQ_SWOF", 15)
    be:sd("HITLANDMODEL", "doorwall07", 0, "ONHIT")
    be:sd("MODELCTRL", "g_d1door", 7, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
    be:FLGset(112, 1)
end
