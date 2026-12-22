-- ded_g_d2bkstone.lua
-- When a g_d2bkstone stone is destroyed, sets the flag that belongs to its number, counted from flag 166.
local ramNo = be:MDLgetRamNo()
be:FLGset(ramNo + 166, 1)
