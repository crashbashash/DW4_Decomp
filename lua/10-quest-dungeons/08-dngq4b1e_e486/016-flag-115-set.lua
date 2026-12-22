-- ded_g_d2bkstone.lua
-- When the breakable stone (g_d2bkstone) is destroyed, sets flag 115 so that it is not put there again when the stage
-- is next entered.
if be:MDLgetRamNo() == 0 then
    be:FLGset(115, 1)
end
