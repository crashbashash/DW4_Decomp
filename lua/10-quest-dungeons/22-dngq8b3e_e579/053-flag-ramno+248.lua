-- ded_g_dscrap.lua
-- Runs when one of the g_dscrap objects is destroyed and sets a flag of its own for each copy: 248 plus the number of
-- the copy.
be:FLGset(be:MDLgetRamNo() + 248, 1)
