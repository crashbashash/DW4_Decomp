-- ded_g_dcellwall.lua
-- When copy 0 of the g_dcellwall wall dies, sets flag 162, so that the wall is not put up again the next time the
-- stage starts.
if be:MDLgetRamNo() == 0 then
    be:FLGset(162, 1)
end
