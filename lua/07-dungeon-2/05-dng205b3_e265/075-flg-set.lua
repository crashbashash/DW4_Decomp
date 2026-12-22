-- ded_g_d2bkstone.lua
-- Runs when a breakable stone (g_d2bkstone) of the dungeon is destroyed: sets the flag that belongs to that stone,
-- flag 214 plus the stone's number.
local ramNo = be:MDLgetRamNo()
be:FLGset(ramNo + 214, 1)
