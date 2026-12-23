-- wat_r_drail02.lua
-- Called by the sequence SQ_WAIT of the rail model r_drail02, so when the line stands idle: hides the Trailmon that
-- belongs to this rail (0 or 1) and sets that line's mode variable, g_r01mode or g_r02mode, back to 0. The areas of
-- matt20.lua and matt21.lua set these to 3; what mode 3 stands for is not known.
if be:MDLgetRamNo() == 0 then
    g_r01mode = 0
    be:sd("MODELCTRL", "g_dtrailmon", 0, "SQ_HIDE")
elseif be:MDLgetRamNo() == 1 then
    g_r02mode = 0
    be:sd("MODELCTRL", "g_dtrailmon", 1, "SQ_HIDE")
end
