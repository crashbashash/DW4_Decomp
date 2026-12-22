-- ded_g_dscrap.lua
-- Runs when a g_dscrap object is destroyed and sets the stage's flag 100 plus the number of that copy, which records
-- which one is gone.
be:FLGset(100 + be:MDLgetRamNo(), 1)
