-- ded_g_d2bkstone.lua
-- When breakable stone 0 is destroyed, sets flag 115, so that the stone is not put back when the stage is loaded
-- again.
if be:MDLgetRamNo() == 0 then
    be:FLGset(115, 1)
end
