-- hit_g_dbutton1.lua
-- Called from the button's own switching-on sequence SQ_SWON, so the button is already switching on. Button 0 opens
-- door 2 and sets flag 100, button 1 opens door 3 and sets flag 101; start.lua then shows button and door as switched
-- on in later visits. The first of the two also removes g_dcap objects 44 to 73, the lids that hide the area behind.
local local_0
if be:MDLgetRamNo() == 0 then
    -- The door opens after half a second; its invisible wall goes a quarter of a second later.
    be:sd("MODELCTRL", "g_d1door", 2, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
    -- Flag 100: button 0 is pressed and door 2 open.
    be:FLGset(100, 1)
    -- Flag 101 is the other button's. If it is set, the 30 lids, the same for both doors, are gone already.
    if be:FLGisOn(101) ~= 1 then
        for ramNo = 44, 73 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
elseif be:MDLgetRamNo() == 1 then
    be:sd("MODELCTRL", "g_d1door", 3, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
    -- Flag 101: button 1 is pressed and door 3 open.
    be:FLGset(101, 1)
    if be:FLGisOn(100) ~= 1 then
        for ramNo = 44, 73 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
end
