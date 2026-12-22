-- matt09.lua
-- When no player is left in the area, powers button 0 (g_dbutton1) up again.
if be:MATisPlayer() ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
end
