-- matt12.lua
-- Turns damage floors 13 to 16 and arrow shooters 13 to 15 on while a player is in the area, and off when nobody is
-- left in it.
local local_0
if be:MATisPlayer() == 1 then
    for ramNo = 13, 16 do
        be:sd("MODELCTRL", "g_ddamagefloor", ramNo, "SETLABEL", "SQ_WAIT/ON")
    end
    for ramNo = 13, 15 do
        be:sd("MODELCTRL", "g_darrowshotter", ramNo, "SQ_POWERON2")
    end
else
    for ramNo = 13, 16 do
        be:sd("MODELCTRL", "g_ddamagefloor", ramNo, "SETLABEL", "SQ_WAIT/OFF")
    end
    for ramNo = 13, 15 do
        be:sd("MODELCTRL", "g_darrowshotter", ramNo, "SQ_POWEROF")
    end
end
