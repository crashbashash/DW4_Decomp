-- ded_g_d2bkstone.lua
-- Called by the stone's sequence SQ_DDMG when a g_d2bkstone stone breaks. Sets the flag of that stone: 166 for stone
-- 0, 167 for stone 1 and so on. The stage's start uses flags 133 to 174 to restore what was already done.
local ramNo = be:MDLgetRamNo()
be:FLGset(ramNo + 166, 1)
