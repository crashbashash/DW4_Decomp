-- hit_g_dbutton2.lua
-- When one of the four floor-door buttons (g_dbutton2) is hit, remembers it as pressed. Once all four are pressed,
-- they stay on, doors 8 and 10 open and flag 140 is set, which records that the button puzzle is solved.
if be:MDLgetRamNo() == 0 then
    g_button01 = 1
elseif be:MDLgetRamNo() == 1 then
    g_button02 = 1
elseif be:MDLgetRamNo() == 2 then
    g_button03 = 1
elseif be:MDLgetRamNo() == 3 then
    g_button04 = 1
end
local count = 0
if g_button01 == 1 then
    count = count + 1
end
if g_button02 == 1 then
    count = count + 1
end
if g_button03 == 1 then
    count = count + 1
end
if g_button04 == 1 then
    count = count + 1
end
if count == 4 then
    for ramNo = 0, 3 do
        be:sd("MODELCTRL", "g_dbutton2", ramNo, "SQ_ONLOOP")
    end
    be:sd("MODELCTRL", "g_d4door", 8, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT", 45)
    be:sd("MODELCTRL", "g_d4door", 10, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
    be:FLGset(140, 1)
end
