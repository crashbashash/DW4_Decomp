-- math03.lua
-- Switches on cannons 6 and 7 of the desert canyon when a player is in the area.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_cannon01", 6, "SQ_POWERON")
    be:sd("MODELCTRL", "g_cannon01", 7, "SQ_POWERON")
end
