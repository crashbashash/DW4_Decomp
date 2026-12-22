-- matt03.lua
-- Switches arrow shooters 6 and 9 on while a player is in the area, and off again when nobody is left there.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_darrowshotter", 6, "SQ_POWERON2")
    be:sd("MODELCTRL", "g_darrowshotter", 9, "SQ_POWERON2")
else
    be:sd("MODELCTRL", "g_darrowshotter", 6, "SQ_POWEROF")
    be:sd("MODELCTRL", "g_darrowshotter", 9, "SQ_POWEROF")
end
