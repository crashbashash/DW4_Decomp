-- ded_g_dscrap.lua
-- When a scrap object (g_dscrap) is destroyed, sets the flag that belongs to its copy, counted up from flag 251 for
-- copy 0. The stage's start places copy 0 only while its flag is off.
local ramNo = be:MDLgetRamNo()
be:FLGset(251 + ramNo, 1)
