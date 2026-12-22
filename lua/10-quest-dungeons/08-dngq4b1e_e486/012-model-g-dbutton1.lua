-- matt09.lua
-- Powers floor device button 1 (g_dbutton1) on again once no player is left in the area.
if be:MATisPlayer() ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
end
