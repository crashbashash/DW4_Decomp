-- ded_g_d2bkstone.lua
-- When breakable stone 0 is destroyed, sets flag 138, so that the stone is not put back when the stage is entered
-- again.
if be:MDLgetRamNo() == 0 then
    be:FLGset(138, 1)
end
