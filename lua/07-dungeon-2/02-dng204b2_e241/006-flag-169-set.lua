-- ded_g_d2dktower.lua
-- Runs when a g_d2dktower tower dies and records it: flag 169 for tower 0, flag 170 for tower 1. With its flag on, a
-- tower is not placed again and the enemy groups tied to it stop restarting.
if be:MDLgetRamNo() == 0 then
    be:FLGset(169, 1)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(170, 1)
end
