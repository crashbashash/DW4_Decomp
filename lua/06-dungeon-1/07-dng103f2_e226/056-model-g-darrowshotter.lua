-- matt04.lua
-- Switches arrow shooter 4 on while a player is in this area, and off again when nobody is left in it.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_darrowshotter", 4, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_darrowshotter", 4, "SQ_POWEROF")
end
