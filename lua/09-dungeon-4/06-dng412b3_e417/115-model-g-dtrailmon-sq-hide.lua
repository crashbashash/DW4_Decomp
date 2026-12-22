-- wat_r_drail01.lua
-- Called by a sequence of the rail model: hides the Trailmon that belongs to this one of the four rails and sets that
-- rail's mode variable (g_r01mode to g_r04mode) back to 0.
if be:MDLgetRamNo() == 0 then
    g_r01mode = 0
    be:sd("MODELCTRL", "g_dtrailmon", 0, "SQ_HIDE")
elseif be:MDLgetRamNo() == 1 then
    g_r02mode = 0
    be:sd("MODELCTRL", "g_dtrailmon", 1, "SQ_HIDE")
elseif be:MDLgetRamNo() == 2 then
    g_r03mode = 0
    be:sd("MODELCTRL", "g_dtrailmon", 2, "SQ_HIDE")
elseif be:MDLgetRamNo() == 3 then
    g_r04mode = 0
    be:sd("MODELCTRL", "g_dtrailmon", 3, "SQ_HIDE")
end
