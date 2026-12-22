-- hit_g_dbutton1.lua
-- When one of the two door buttons is hit for the first time, opens its door and removes the invisible wall there:
-- button 0 opens door 2 and sets flag 154 (button 0 pressed), button 1 opens door 3 and sets flag 155 (button 1
-- pressed).
be:MDLsetDMGTurn(0)
if be:MDLgetRamNo() == 0 and be:FLGisOn(154) == 0 then
    be:sd("MODELCTRL", "g_d3door", 2, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
    be:FLGset(154, 1)
elseif be:MDLgetRamNo() == 1 and be:FLGisOn(155) == 0 then
    be:sd("MODELCTRL", "g_d3door", 3, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
    be:FLGset(155, 1)
end
