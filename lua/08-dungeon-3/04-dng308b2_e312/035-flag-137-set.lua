-- ded_g_dcellwall.lua
-- When a cell wall (g_dcellwall) is destroyed, sets flag 137 for wall 0 or flag 138 for wall 1, so that the wall is
-- not put back when the stage is loaded again.
if be:MDLgetRamNo() == 0 then
    be:FLGset(137, 1)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(138, 1)
end
