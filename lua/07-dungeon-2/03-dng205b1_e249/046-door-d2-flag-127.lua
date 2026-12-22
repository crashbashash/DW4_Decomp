-- hit_g_dbutton1.lua
-- When a button (g_dbutton1) is hit, opens its doors and sets its flag: buttons 0 and 1, there only for a single
-- player, together open door 7 (flags 125, 126); button 2 opens doors 2 and 3 (127), button 3 door 8 (128).
be:MDLsetDMGTurn(0)
if be:MDLgetRamNo() == 0 and be:FLGisOn(125) == 0 then
    if be:FLGisOn(126) == 1 then
        be:sd("MODELCTRL", "g_d2door", 7, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
    end
    be:FLGset(125, 1)
elseif be:MDLgetRamNo() == 1 and be:FLGisOn(126) == 0 then
    if be:FLGisOn(125) == 1 then
        be:sd("MODELCTRL", "g_d2door", 7, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
    end
    be:FLGset(126, 1)
elseif be:MDLgetRamNo() == 2 and be:FLGisOn(127) == 0 then
    be:sd("MODELCTRL", "g_d2door", 2, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
    be:sd("MODELCTRL", "g_d2door", 3, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
    be:FLGset(127, 1)
elseif be:MDLgetRamNo() == 3 and be:FLGisOn(128) == 0 then
    be:sd("MODELCTRL", "g_d2door", 8, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT", 45)
    be:FLGset(128, 1)
end
