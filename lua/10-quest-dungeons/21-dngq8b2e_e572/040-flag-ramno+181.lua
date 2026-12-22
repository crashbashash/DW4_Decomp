-- ded_g_dscrap.lua
-- When one of the g_dscrap objects is destroyed, sets the flag that belongs to this copy: 181 plus the number of the
-- copy.
be:FLGset(be:MDLgetRamNo() + 181, 1)
