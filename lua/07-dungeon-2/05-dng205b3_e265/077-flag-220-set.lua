-- ded_g_d2dktower.lua
-- Runs when the dark tower (g_d2dktower) is destroyed: sets flag 220, which keeps the tower from being put up again
-- and enemy groups 3, 16, 17 and 18 from being restarted.
if be:MDLgetRamNo() == 0 then
    be:FLGset(220, 1)
end
