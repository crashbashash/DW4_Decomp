-- matt05.lua
-- Switches arrow shooter 2 on while a player is in its area, and off again when nobody is left in it.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_darrowshotter", 2, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_darrowshotter", 2, "SQ_POWEROF")
end
