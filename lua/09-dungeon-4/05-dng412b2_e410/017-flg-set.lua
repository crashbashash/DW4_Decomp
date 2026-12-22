-- ded_g_dscrap.lua
-- When a scrap object dies, sets the flag for that copy, counted up from flag 284 for copy 0, so that a destroyed one
-- stays gone: the stage's start places copy 0 only while flag 284 is off.
local ramNo = be:MDLgetRamNo()
be:FLGset(284 + ramNo, 1)
