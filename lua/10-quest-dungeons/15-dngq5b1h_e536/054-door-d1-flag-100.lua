-- hit_g_dbutton1.lua
-- When button 0 or 1 is hit, opens door 2 or 3 with its invisible wall and sets flag 100 or 101, which keeps it open.
-- The first of the two also removes g_dcap objects 44 to 73.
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
end
