-- ded_g_d2bkstone.lua
-- Runs when one of the two g_d2bkstone objects is destroyed: copy 0 sets flag 129, copy 1 sets flag 130. The stage's
-- start places each copy only while its flag is off, so a destroyed one stays away.
if be:MDLgetRamNo() == 0 then
    be:FLGset(129, 1)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(130, 1)
end
