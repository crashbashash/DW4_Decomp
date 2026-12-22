-- wat_r_drail02.lua
-- Called by a sequence of the rail model r_drail02: hides the Trailmon that belongs to this rail (0 or 1) and sets
-- that line's mode variable, g_r01mode or g_r02mode, back to 0.
if be:MDLgetRamNo() == 0 then
    g_r01mode = 0
    be:sd("MODELCTRL", "g_dtrailmon", 0, "SQ_HIDE")
elseif be:MDLgetRamNo() == 1 then
    g_r02mode = 0
    be:sd("MODELCTRL", "g_dtrailmon", 1, "SQ_HIDE")
end
