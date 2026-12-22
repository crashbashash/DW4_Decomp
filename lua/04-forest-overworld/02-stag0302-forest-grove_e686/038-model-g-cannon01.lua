-- matg04.lua
-- Switches cannons 2 and 3 on while a player is in this area, and off again when nobody is left in it.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_cannon01", 2, "SQ_POWERON")
    be:sd("MODELCTRL", "g_cannon01", 3, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_cannon01", 2, "SQ_POWEROF")
    be:sd("MODELCTRL", "g_cannon01", 3, "SQ_POWEROF")
end
