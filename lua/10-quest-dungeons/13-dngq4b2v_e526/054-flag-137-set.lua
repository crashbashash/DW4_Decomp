-- ded_g_d2dktower.lua
-- Runs when the tower g_d2dktower is destroyed: for tower 0 it sets flag 137, so that the tower is not put up again
-- and enemy group 6 is no longer started.
if be:MDLgetRamNo() == 0 then
    be:FLGset(137, 1)
end
