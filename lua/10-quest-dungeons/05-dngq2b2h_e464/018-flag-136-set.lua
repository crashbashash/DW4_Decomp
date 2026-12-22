-- ded_g_d2bkstone.lua
-- Runs when the breakable stone (g_d2bkstone) is destroyed: sets flag 136, so that the stage's start script does not
-- put the stone there again.
be:FLGset(136, 1)
