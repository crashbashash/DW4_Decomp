-- math02.lua
-- Switches on cannons 4 and 5 of the desert canyon when a player is in the area.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_cannon01", 4, "SQ_POWERON")
    be:sd("MODELCTRL", "g_cannon01", 5, "SQ_POWERON")
end
