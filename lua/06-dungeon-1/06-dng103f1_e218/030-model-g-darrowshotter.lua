-- matt03.lua
-- Switches arrow shooter 0 on while a player is in its area and off when nobody is there.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_darrowshotter", 0, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_darrowshotter", 0, "SQ_POWEROF")
end
