-- ded_g_dcellwall.lua
-- Runs when one of the g_dcellwall walls is destroyed and sets a flag of its own for that copy: 171 plus the number
-- of the copy.
be:FLGset(be:MDLgetRamNo() + 171, 1)
