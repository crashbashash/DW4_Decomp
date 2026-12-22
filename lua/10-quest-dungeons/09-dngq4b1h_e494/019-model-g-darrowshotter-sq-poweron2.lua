-- matt06.lua
-- Turns the arrow shooter traps 0 to 3 and 5 to 13 on while a player is in the area, and off when nobody is left in
-- it. Shooter 4 has its own area.
local local_0
if be:MATisPlayer() == 1 then
    for ramNo = 0, 3 do
        be:sd("MODELCTRL", "g_darrowshotter", ramNo, "SQ_POWERON2")
    end
    for ramNo = 5, 13 do
        be:sd("MODELCTRL", "g_darrowshotter", ramNo, "SQ_POWERON2")
    end
else
    for ramNo = 0, 3 do
        be:sd("MODELCTRL", "g_darrowshotter", ramNo, "SQ_POWEROF")
    end
    for ramNo = 5, 13 do
        be:sd("MODELCTRL", "g_darrowshotter", ramNo, "SQ_POWEROF")
    end
end
