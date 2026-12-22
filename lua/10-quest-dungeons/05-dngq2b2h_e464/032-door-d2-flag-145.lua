-- hit_g_dbutton1.lua
-- Runs when one of the four buttons is hit: sets that button's flag (145 to 148). When all four are on, door 4 opens
-- and flag 135 is set, after which the start script no longer starts the box group GBOX-V02.
if be:MDLgetRamNo() == 0 and be:FLGisOn(145) ~= 1 then
    be:FLGset(145, 1)
    if be:FLGisOn(146) + be:FLGisOn(147) + be:FLGisOn(148) == 3 then
        be:sd("MODELCTRL", "g_d2door", 4, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
        be:FLGset(135, 1)
    end
elseif be:MDLgetRamNo() == 1 and be:FLGisOn(146) ~= 1 then
    be:FLGset(146, 1)
    if be:FLGisOn(145) + be:FLGisOn(147) + be:FLGisOn(148) == 3 then
        be:sd("MODELCTRL", "g_d2door", 4, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
        be:FLGset(135, 1)
    end
elseif be:MDLgetRamNo() == 2 and be:FLGisOn(147) ~= 1 then
    be:FLGset(147, 1)
    if be:FLGisOn(145) + be:FLGisOn(146) + be:FLGisOn(148) == 3 then
        be:sd("MODELCTRL", "g_d2door", 4, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
        be:FLGset(135, 1)
    end
elseif be:MDLgetRamNo() == 3 and be:FLGisOn(148) ~= 1 then
    be:FLGset(148, 1)
    if be:FLGisOn(145) + be:FLGisOn(146) + be:FLGisOn(147) == 3 then
        be:sd("MODELCTRL", "g_d2door", 4, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
        be:FLGset(135, 1)
    end
end
