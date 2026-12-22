-- ded_g_d2bkstone.lua
-- Runs when the breakable stone (g_d2bkstone) is destroyed: for stone 0 it sets flag 138, so that the stone is not
-- put into the stage again.
if be:MDLgetRamNo() == 0 then
    be:FLGset(138, 1)
end
