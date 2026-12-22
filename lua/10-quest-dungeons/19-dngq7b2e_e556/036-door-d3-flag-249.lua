-- hit_g_dbutton1.lua
-- When one of the four door buttons is hit, opens its door for good: button 0 door 12, 1 door 15, 2 door 13, 3 door
-- 14 (flags 249 to 252). Button 0 also switches on button 3 and opens its door; button 1 does the same for button 2.
if be:MDLgetRamNo() == 0 then
    be:FLGset(249, 1)
    be:sd("MODELCTRL", "g_d3door", 12, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT", 45)
    if be:FLGisOn(252) ~= 1 then
        be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_SILENTON")
        be:FLGset(252, 1)
        be:sd("MODELCTRL", "g_d3door", 14, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall15", 0, "OFFHIT", 45)
    end
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(250, 1)
    be:sd("MODELCTRL", "g_d3door", 15, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall16", 0, "OFFHIT", 45)
    if be:FLGisOn(251) ~= 1 then
        be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_SILENTON")
        be:FLGset(251, 1)
        be:sd("MODELCTRL", "g_d3door", 13, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT", 45)
    end
elseif be:MDLgetRamNo() == 2 then
    be:FLGset(251, 1)
    be:sd("MODELCTRL", "g_d3door", 13, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT", 45)
elseif be:MDLgetRamNo() == 3 then
    be:FLGset(252, 1)
    be:sd("MODELCTRL", "g_d3door", 14, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall15", 0, "OFFHIT", 45)
end
