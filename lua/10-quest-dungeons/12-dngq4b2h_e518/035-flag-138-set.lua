-- ded_g_d2bkstone.lua
-- Runs when the breakable stone g_d2bkstone is destroyed, and sets flag 138 for stone 0, so that it is not there
-- again when the stage is next set up.
if be:MDLgetRamNo() == 0 then
    be:FLGset(138, 1)
end
