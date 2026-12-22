-- matt01.lua
-- Switches arrow shooters 0 and 1 on while a player is in the area, and off again when nobody is left there.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_darrowshotter", 0, "SQ_POWERON2")
    be:sd("MODELCTRL", "g_darrowshotter", 1, "SQ_POWERON2")
else
    be:sd("MODELCTRL", "g_darrowshotter", 0, "SQ_POWEROF")
    be:sd("MODELCTRL", "g_darrowshotter", 1, "SQ_POWEROF")
end
