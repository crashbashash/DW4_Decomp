-- ded_g_d2bkstone.lua
-- When the breakable stone g_d2bkstone (copy 0) is destroyed, sets flag 115, so that the stone is not placed again
-- when the stage is next set up.
if be:MDLgetRamNo() == 0 then
    be:FLGset(115, 1)
end
