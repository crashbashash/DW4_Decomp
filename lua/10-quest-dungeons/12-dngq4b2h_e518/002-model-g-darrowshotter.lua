-- matt01.lua
-- Switches the trap arrow shooter 0 on while a player is in its area, and off again when nobody is left there.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_darrowshotter", 0, "SQ_POWERON2")
else
    be:sd("MODELCTRL", "g_darrowshotter", 0, "SQ_POWEROF")
end
