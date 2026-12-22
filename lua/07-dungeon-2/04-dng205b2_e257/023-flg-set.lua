-- ded_g_d2dktower.lua
-- When a g_d2dktower tower is destroyed, sets the flag for its number, counted from flag 173. For tower 0 this is
-- flag 173, which stops enemy groups 2, 13, 14 and 15 from starting again when finished.
local ramNo = be:MDLgetRamNo()
be:FLGset(ramNo + 173, 1)
