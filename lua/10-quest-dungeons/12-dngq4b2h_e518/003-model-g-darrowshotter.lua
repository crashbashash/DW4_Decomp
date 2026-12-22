-- matt02.lua
-- Switches the trap arrow shooters 1, 2 and 5 on while a player is in their area, and off again when nobody is left
-- there.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_darrowshotter", 1, "SQ_POWERON2")
    be:sd("MODELCTRL", "g_darrowshotter", 2, "SQ_POWERON2")
    be:sd("MODELCTRL", "g_darrowshotter", 5, "SQ_POWERON2")
else
    be:sd("MODELCTRL", "g_darrowshotter", 1, "SQ_POWEROF")
    be:sd("MODELCTRL", "g_darrowshotter", 2, "SQ_POWEROF")
    be:sd("MODELCTRL", "g_darrowshotter", 5, "SQ_POWEROF")
end
