-- matg00.lua
-- Switches cannons 0 and 1 on while a player is in this area, and off again when nobody is left in it.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_cannon01", 0, "SQ_POWERON")
    be:sd("MODELCTRL", "g_cannon01", 1, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_cannon01", 0, "SQ_POWEROF")
    be:sd("MODELCTRL", "g_cannon01", 1, "SQ_POWEROF")
end
