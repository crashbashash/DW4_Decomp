-- ded_g_dscrap.lua
-- When one of the g_dscrap objects is destroyed, sets the stage flag that belongs to that copy: flag 248 plus the
-- copy's number.
be:FLGset(be:MDLgetRamNo() + 248, 1)
