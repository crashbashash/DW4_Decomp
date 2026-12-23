-- wat_r_drail01.lua
-- Called by the rail model's sequence SQ_WAIT, in which the rail stands idle: hides the Trailmon that belongs to this
-- one of the four rails and sets that rail's mode (g_r01mode to g_r04mode) back to 0, idle. The areas matt03.lua to
-- matt12.lua start a Trailmon only while its rail is idle, so it can then come again.
if be:MDLgetRamNo() == 0 then
    -- Mode of rail 0; g_r02mode to g_r04mode belong to rails 1 to 3. 0 is idle, 2 a rare special movement; on rail 3,
    -- mode 3 is the one in which Trailmon offers the ride back.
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
