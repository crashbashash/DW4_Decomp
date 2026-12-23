-- ded_g_dscrap.lua
-- Called by the sequence SQ_DDMG of a g_dscrap object, when it breaks up: sets flag 100 plus the number of the copy
-- (this scrap is gone). When the players move to another block, trans.lua puts copy 0 back if flag 100 is on and
-- clears the flag.
be:FLGset(100 + be:MDLgetRamNo(), 1)
