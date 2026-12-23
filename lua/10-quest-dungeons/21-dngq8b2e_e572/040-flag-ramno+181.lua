-- ded_g_dscrap.lua
-- Called from the destruction sequence of a scrap object (g_dscrap), which a thunder hit sets off. Sets the flag of
-- this copy, 181 plus its number counted from 0, to record that it is destroyed. The stage's start script sets up the
-- scrap.
be:FLGset(be:MDLgetRamNo() + 181, 1)
