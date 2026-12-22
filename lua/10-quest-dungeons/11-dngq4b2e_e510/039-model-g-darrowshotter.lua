-- matt02.lua
-- Switches arrow shooters 3 and 4 on while a player is in the area, and off when nobody is in it.
local local_0
if be:MATisPlayer() == 1 then
    for ramNo = 3, 4 do
        be:sd("MODELCTRL", "g_darrowshotter", ramNo, "SQ_POWERON")
    end
else
    for ramNo = 3, 4 do
        be:sd("MODELCTRL", "g_darrowshotter", ramNo, "SQ_POWEROF")
    end
end
