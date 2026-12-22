-- matt04.lua
-- Switches the arrow shooter on while a player is in the area, and off when nobody is left in it.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_darrowshotter", 0, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_darrowshotter", 0, "SQ_POWEROF")
end
