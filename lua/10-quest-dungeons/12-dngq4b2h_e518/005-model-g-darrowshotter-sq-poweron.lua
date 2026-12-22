-- matt04.lua
-- Switches the trap arrow shooters 3 and 4 on while a player is in their area, and off again when nobody is left
-- there.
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
