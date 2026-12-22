-- matt01.lua
-- Switches two damage floors and arrow shooters 0 to 2 on while a player is in the area, and off when nobody is in
-- it.
local local_0
if be:MATisPlayer() == 1 then
    for ramNo = 0, 1 do
        be:sd("MODELCTRL", "g_ddamagefloor", ramNo, "SETLABEL", "SQ_WAIT/ON")
    end
    for ramNo = 0, 2 do
        be:sd("MODELCTRL", "g_darrowshotter", ramNo, "SQ_POWERON2")
    end
else
    for ramNo = 0, 1 do
        be:sd("MODELCTRL", "g_ddamagefloor", ramNo, "SETLABEL", "SQ_WAIT/OFF")
    end
    for ramNo = 0, 2 do
        be:sd("MODELCTRL", "g_darrowshotter", ramNo, "SQ_POWEROF")
    end
end
