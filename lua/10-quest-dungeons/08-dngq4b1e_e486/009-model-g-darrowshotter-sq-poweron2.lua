-- matt06.lua
-- Powers arrow shooters 0 to 3 on, in their second mode, while a player is in the area, and off again when nobody is
-- left in it.
local local_0
if be:MATisPlayer() == 1 then
    for ramNo = 0, 3 do
        be:sd("MODELCTRL", "g_darrowshotter", ramNo, "SQ_POWERON2")
    end
else
    for ramNo = 0, 3 do
        be:sd("MODELCTRL", "g_darrowshotter", ramNo, "SQ_POWEROF")
    end
end
