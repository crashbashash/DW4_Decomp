-- mate00.lua
-- When a player enters the area, switches on the first three Nume pods on the river (0 to 2).
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_numepodz01", 0, "SQ_POWERON")
    be:sd("MODELCTRL", "g_numepodz01", 1, "SQ_POWERON")
    be:sd("MODELCTRL", "g_numepodz01", 2, "SQ_POWERON")
end
