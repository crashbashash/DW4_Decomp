-- ded_g_d2dktower.lua
-- When dark tower 0 is destroyed, sets flag 137. With it on, the tower is not put into the stage again and enemy
-- group 6 is no longer started or restarted.
if be:MDLgetRamNo() == 0 then
    be:FLGset(137, 1)
end
