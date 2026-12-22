-- math04.lua
-- Switches on cannons 8 and 9 of the desert canyon when a player is in the area.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_cannon01", 8, "SQ_POWERON")
    be:sd("MODELCTRL", "g_cannon01", 9, "SQ_POWERON")
end
