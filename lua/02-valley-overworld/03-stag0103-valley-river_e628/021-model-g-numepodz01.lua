-- math01.lua
-- When no player is left in the area, switches off the first three Nume pods on the river (0 to 2).
if be:MATisPlayer() == 0 then
    be:sd("MODELCTRL", "g_numepodz01", 0, "SQ_POWEROF")
    be:sd("MODELCTRL", "g_numepodz01", 1, "SQ_POWEROF")
    be:sd("MODELCTRL", "g_numepodz01", 2, "SQ_POWEROF")
end
