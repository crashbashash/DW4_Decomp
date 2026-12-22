-- ded_g_d2dktower.lua
-- When the dark tower (g_d2dktower, copy 0) is destroyed, sets flag 137, so that the tower is not placed again and
-- enemy group 6 is no longer started.
if be:MDLgetRamNo() == 0 then
    be:FLGset(137, 1)
end
