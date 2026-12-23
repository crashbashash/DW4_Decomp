-- ded_g_dscrap.lua
-- Runs when one of the g_dscrap objects is destroyed, which only a thunder hit can do. Sets a flag for that copy: 248
-- for copy 0, 249 for copy 1, and so on. The stage's start asks for flags up to 249 to leave out what is already
-- done. What the object looks like is not known.
be:FLGset(be:MDLgetRamNo() + 248, 1)
