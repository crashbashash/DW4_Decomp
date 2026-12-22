-- ded_g_d2bkstone.lua
-- When the breakable stone (g_d2bkstone) is destroyed, sets flag 136, so that the stone is not placed again when the
-- stage is next set up.
be:FLGset(136, 1)
